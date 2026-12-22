#include "pokelib/model/Pokemon.hpp"

#include <algorithm>
#include <numeric>
#include <stdexcept>

#include "pokelib/interfaces/IDataRepository.hpp"

namespace pokelib {

Pokemon::Pokemon(const IDataRepository& data, PokemonState state)
    : data_(data),
      species_(data.species(state.speciesId)),
      nature_(data.nature(state.natureId)),
      state_(std::move(state)) {
    const GameConfig& config = data.gameConfig();
    const GrowthRate& growth = data.growthRate(species_.get().growthRateId);

    if (state_.level < 1 || state_.level > config.maxLevel)
        throw std::invalid_argument("level out of range: " + std::to_string(state_.level));

    for (std::size_t i = 0; i < kStatCount; ++i) {
        if (state_.ivs[i] < 0 || state_.ivs[i] > config.maxIv)
            throw std::invalid_argument("IV out of range");
        if (state_.evs[i] < 0 || state_.evs[i] > config.maxEvPerStat)
            throw std::invalid_argument("EV out of range");
    }
    if (std::accumulate(state_.evs.begin(), state_.evs.end(), 0) > config.maxEvTotal)
        throw std::invalid_argument("total EVs out of range");

    if (static_cast<int>(state_.moves.size()) > config.maxMoves)
        throw std::invalid_argument("too many moves");
    for (const auto& slot : state_.moves) {
        data.move(slot.moveId);
        if (slot.maxPp <= 0 || slot.pp < 0 || slot.pp > slot.maxPp)
            throw std::invalid_argument("invalid PP for move " + slot.moveId);
    }

    if (!state_.gender) {
        int sum = species_.get().dexNumber * 31;
        for (std::size_t i = 0; i < kStatCount; ++i) sum += state_.ivs[i] * static_cast<int>(i + 7);
        state_.gender = genderFromRoll(species_.get(), sum % 1000);
    }
    if (!speciesAllowsGender(species_.get(), *state_.gender))
        throw std::invalid_argument("the species " + species_.get().id + " cannot be " +
                                    std::string(genderId(*state_.gender)));

    const auto& normal = species_.get().abilities;
    const auto& hidden = species_.get().hiddenAbilities;
    if (state_.abilityId.empty()) state_.abilityId = normal.front();
    if (std::find(normal.begin(), normal.end(), state_.abilityId) == normal.end() &&
        std::find(hidden.begin(), hidden.end(), state_.abilityId) == hidden.end())
        throw std::invalid_argument("the species " + species_.get().id + " cannot have the ability " +
                                    state_.abilityId);

    experience_ = state_.experience.value_or(growth.expForLevel(state_.level));
    if (growth.levelForExp(experience_) != state_.level)
        throw std::invalid_argument("experience does not match level");

    recalculateStats();
    hp_ = state_.eggSteps > 0 ? 0 : state_.hp.value_or(maxHp());
    for (const auto& move : state_.pendingMoves) {
        data.move(move);
        if (std::any_of(state_.moves.begin(), state_.moves.end(), [&](const MoveSlot& s) { return s.moveId == move; }))
            throw std::invalid_argument("a pending move is already known: " + move);
    }
    pendingMoves_ = state_.pendingMoves;
    state_.pendingMoves.clear();
    if (state_.eggSteps < 0) throw std::invalid_argument("egg steps cannot be negative");
    if (hp_ < 0 || hp_ > maxHp()) throw std::invalid_argument("hp out of range");
    if (hp_ == 0) state_.status = Status::None;
    state_.friendship = std::clamp(state_.friendship, 0, 255);
}

void Pokemon::setOwner(TrainerId id) {
    if (state_.originalTrainerId.empty()) state_.originalTrainerId = id;
    state_.ownerId = std::move(id);
}

void Pokemon::setOriginalTrainer(std::string name, std::string number) {
    if (!state_.originalTrainerName.empty()) return;
    state_.originalTrainerName = std::move(name);
    state_.originalTrainerNumber = std::move(number);
}

int Pokemon::maxLevel() const noexcept {
    return data_.get().gameConfig().maxLevel;
}

int Pokemon::experienceForNextLevel() const {
    const GrowthRate& growth = data_.get().growthRate(species_.get().growthRateId);
    if (state_.level >= maxLevel()) return 0;
    return growth.expForLevel(state_.level + 1) - experience_;
}

PokemonState Pokemon::snapshot() const {
    PokemonState out = state_;
    out.experience = experience_;
    out.hp = hp_;
    out.pendingMoves = pendingMoves_;
    return out;
}

int Pokemon::takeDamage(int amount) {
    const int actual = std::clamp(amount, 0, hp_);
    hp_ -= actual;
    if (hp_ == 0) clearStatus();
    return actual;
}

int Pokemon::heal(int amount) {
    if (isFainted()) return 0;
    const int actual = std::clamp(amount, 0, maxHp() - hp_);
    hp_ += actual;
    return actual;
}

bool Pokemon::stepEgg(int steps) {
    if (!isEgg()) return false;
    state_.eggSteps = std::max(0, state_.eggSteps - steps);
    if (state_.eggSteps > 0) return false;
    hp_ = maxHp();
    return true;
}

void Pokemon::revive(int hp) {
    if (!isFainted() || isEgg()) return;
    hp_ = std::clamp(hp, 1, maxHp());
}

void Pokemon::restoreFully() {
    if (isEgg()) return;
    hp_ = maxHp();
    clearStatus();
    for (auto& slot : state_.moves) slot.pp = slot.maxPp;
}

bool Pokemon::canHaveStatus(Status status) const {
    if (status == Status::None || state_.status != Status::None || isFainted()) return false;
    const auto& immunities = data_.get().battleConfig().statusImmuneTypes;
    auto it = immunities.find(status);
    if (it == immunities.end()) return true;
    for (std::size_t type : species_.get().types)
        if (std::find(it->second.begin(), it->second.end(), type) != it->second.end())
            return false;
    return true;
}

bool Pokemon::setStatus(Status status, int counter) {
    if (!canHaveStatus(status)) return false;
    state_.status = status;
    state_.statusCounter = counter;
    return true;
}

void Pokemon::clearStatus() noexcept {
    state_.status = Status::None;
    state_.statusCounter = 0;
}

bool Pokemon::canLearnByMachine(std::string_view moveId) const {
    const auto& machines = species_.get().machineMoves;
    return std::find(machines.begin(), machines.end(), moveId) != machines.end();
}

bool Pokemon::knowsMove(std::string_view moveId) const {
    return std::any_of(state_.moves.begin(), state_.moves.end(),
                       [&](const MoveSlot& s) { return s.moveId == moveId; });
}

bool Pokemon::hasFreeMoveSlot() const {
    return static_cast<int>(state_.moves.size()) < data_.get().gameConfig().maxMoves;
}

MoveSlot Pokemon::makeSlot(std::string_view moveId) const {
    const MoveData& move = data_.get().move(moveId);
    return {move.id, move.pp, move.pp};
}

bool Pokemon::learnMove(std::string_view moveId) {
    MoveSlot slot = makeSlot(moveId);
    if (knowsMove(moveId) || !hasFreeMoveSlot()) return false;
    state_.moves.push_back(std::move(slot));
    return true;
}

void Pokemon::replaceMove(std::size_t slot, std::string_view moveId) {
    if (slot >= state_.moves.size()) throw std::out_of_range("move slot out of range");
    if (knowsMove(moveId)) throw std::invalid_argument("move already known: " + std::string(moveId));
    if (!canForgetMove(slot)) throw std::invalid_argument("an HM move cannot be forgotten");
    state_.moves[slot] = makeSlot(moveId);
}

bool Pokemon::canForgetMove(std::size_t slot) const {
    if (slot >= state_.moves.size()) throw std::out_of_range("move slot out of range");
    return !data_.get().move(state_.moves[slot].moveId).hm;
}

TransformState Pokemon::ownForm() const {
    return TransformState{species_, stats_, state_.abilityId, state_.moves};
}

void Pokemon::transformInto(const Pokemon& target, int movePp) {
    if (&target == this) throw std::invalid_argument("a Pokemon cannot transform into itself");
    if (movePp < 1) throw std::invalid_argument("transformed moves need at least 1 PP");
    TransformState form{target.species(), target.stats(), target.abilityId(), {}};
    form.stats[index(Stat::Hp)] = stats_[index(Stat::Hp)];
    for (const MoveSlot& slot : target.moves()) {
        const int pp = std::min(slot.maxPp, movePp);
        form.moves.push_back(MoveSlot{slot.moveId, pp, pp});
    }
    transform_ = std::move(form);
}

void Pokemon::assumeForm(const SpeciesData& form) {
    if (transform_ && !transform_->battleForm) throw std::logic_error("a transformed Pokemon cannot assume a form");
    TransformState state{form, statsFor(form), state_.abilityId, {}};
    state.stats[index(Stat::Hp)] = stats_[index(Stat::Hp)];
    state.battleForm = true;
    transform_ = std::move(state);
}

void Pokemon::overrideMove(std::size_t slot, std::string_view moveId, int pp) {
    if (slot >= moves().size()) throw std::out_of_range("move slot out of range");
    if (pp < 1) throw std::invalid_argument("an overridden move needs at least 1 PP");
    data_.get().move(moveId);
    if (!transform_) transform_ = ownForm();
    else if (transform_->battleForm) {
        transform_->moves = state_.moves;
        transform_->battleForm = false;
    }
    transform_->moves[slot] = MoveSlot{std::string(moveId), pp, pp};
}

bool Pokemon::usePp(std::size_t slot) {
    auto& list = activeMoves();
    if (slot >= list.size()) throw std::out_of_range("move slot out of range");
    if (list[slot].pp <= 0) return false;
    --list[slot].pp;
    return true;
}

int Pokemon::restorePp(std::size_t slot, int amount) {
    auto& list = activeMoves();
    if (slot >= list.size()) throw std::out_of_range("move slot out of range");
    MoveSlot& s = list[slot];
    const int actual = std::clamp(amount, 0, s.maxPp - s.pp);
    s.pp += actual;
    return actual;
}

int Pokemon::totalEvs() const noexcept { return std::accumulate(state_.evs.begin(), state_.evs.end(), 0); }

bool Pokemon::raiseMaxPp(std::size_t slot, int maxUps, int percentPerUp) {
    if (slot >= state_.moves.size()) throw std::out_of_range("move slot out of range");
    MoveSlot& s = state_.moves[slot];
    if (s.ppUps >= maxUps) return false;
    const int base = data_.get().move(s.moveId).pp;
    const int gain = std::max(1, base * percentPerUp / 100);
    ++s.ppUps;
    s.maxPp += gain;
    s.pp += gain;
    return true;
}

std::vector<std::string> Pokemon::relearnableMoves() const {
    std::vector<std::string> out;
    for (const auto& entry : species_.get().learnset) {
        if (entry.level > state_.level || knowsMove(entry.moveId)) continue;
        if (std::find(out.begin(), out.end(), entry.moveId) == out.end()) out.push_back(entry.moveId);
    }
    return out;
}

void Pokemon::learnPendingMove(std::string_view moveId, std::size_t replaceSlot) {
    auto it = std::find(pendingMoves_.begin(), pendingMoves_.end(), moveId);
    if (it == pendingMoves_.end())
        throw std::invalid_argument("move is not pending: " + std::string(moveId));
    if (hasFreeMoveSlot())
        learnMove(moveId);
    else
        replaceMove(replaceSlot, moveId);
    pendingMoves_.erase(it);
}

void Pokemon::discardPendingMove(std::string_view moveId) {
    pendingMoves_.erase(std::remove(pendingMoves_.begin(), pendingMoves_.end(), moveId),
                        pendingMoves_.end());
}

void Pokemon::learnLevelMoves(int level, LevelUpResult& result) {
    for (const auto& entry : species_.get().learnset) {
        if (entry.level != level || knowsMove(entry.moveId)) continue;
        if (learnMove(entry.moveId)) {
            result.learnedMoves.push_back(entry.moveId);
        } else if (std::find(pendingMoves_.begin(), pendingMoves_.end(), entry.moveId) ==
                   pendingMoves_.end()) {
            pendingMoves_.push_back(entry.moveId);
            result.pendingMoves.push_back(entry.moveId);
        }
    }
}

LevelUpResult Pokemon::gainExperience(int amount) {
    const GrowthRate& growth = data_.get().growthRate(species_.get().growthRateId);
    LevelUpResult result;
    result.newLevel = state_.level;
    if (amount <= 0 || state_.level >= maxLevel()) return result;

    experience_ = std::min(experience_ + amount, growth.expForLevel(maxLevel()));
    while (state_.level < maxLevel() && experience_ >= growth.expForLevel(state_.level + 1)) {
        ++state_.level;
        ++result.levelsGained;
        learnLevelMoves(state_.level, result);
    }
    result.newLevel = state_.level;
    if (result.levelsGained > 0) recalculateStats();
    return result;
}

int Pokemon::addEv(Stat stat, int amount) {
    const GameConfig& config = data_.get().gameConfig();
    const int total = std::accumulate(state_.evs.begin(), state_.evs.end(), 0);
    int& ev = state_.evs[index(stat)];
    const int gained =
        std::clamp(std::min({amount, config.maxEvPerStat - ev, config.maxEvTotal - total}), 0, amount);
    if (gained > 0) {
        ev += gained;
        recalculateStats();
    }
    return gained;
}

void Pokemon::changeFriendship(int delta) {
    state_.friendship = std::clamp(state_.friendship + delta, 0, 255);
}

std::optional<std::string> Pokemon::levelEvolution() const {
    for (const auto& ev : species_.get().evolutions)
        if (ev.trigger == EvolutionTrigger::Level && state_.level >= ev.level)
            return ev.targetSpeciesId;
    return std::nullopt;
}

std::optional<std::string> Pokemon::itemEvolution(std::string_view itemId) const {
    for (const auto& ev : species_.get().evolutions)
        if (ev.trigger == EvolutionTrigger::Item && ev.itemId == itemId) return ev.targetSpeciesId;
    return std::nullopt;
}

std::optional<std::string> Pokemon::friendshipEvolution(std::string_view periodId) const {
    for (const auto& ev : species_.get().evolutions)
        if (ev.trigger == EvolutionTrigger::Friendship && state_.friendship >= ev.friendship &&
            (ev.periodId.empty() || ev.periodId == periodId))
            return ev.targetSpeciesId;
    return std::nullopt;
}

std::optional<std::string> Pokemon::tradeEvolution() const {
    for (const auto& ev : species_.get().evolutions)
        if (ev.trigger == EvolutionTrigger::Trade && (ev.heldItemId.empty() || ev.heldItemId == state_.heldItemId))
            return ev.targetSpeciesId;
    return std::nullopt;
}

void Pokemon::evolveTo(std::string_view speciesId) {
    const bool valid = std::any_of(species_.get().evolutions.begin(), species_.get().evolutions.end(),
                                   [&](const Evolution& e) { return e.targetSpeciesId == speciesId; });
    if (!valid)
        throw std::invalid_argument(species_.get().id + " cannot evolve into " + std::string(speciesId));
    species_ = data_.get().species(speciesId);
    state_.speciesId = species_.get().id;
    recalculateStats();
}

StatArray<int> Pokemon::statsFor(const SpeciesData& species) const {
    const GameConfig& config = data_.get().gameConfig();
    StatArray<int> result{};
    for (std::size_t i = 0; i < kStatCount; ++i) {
        const int core = (config.statBaseMultiplier * species.baseStats[i] + state_.ivs[i] +
                          state_.evs[i] / config.statEvDivisor) * state_.level / config.statLevelDivisor;
        if (i == index(Stat::Hp))
            result[i] = core + state_.level + config.hpLevelBonus;
        else
            result[i] = (core + config.statFlatBonus) * nature_.get().modifierPercent(static_cast<Stat>(i), config) / 100;
    }
    return result;
}

void Pokemon::recalculateStats() {
    const int oldMaxHp = stats_[index(Stat::Hp)];
    stats_ = statsFor(species_.get());
    if (oldMaxHp > 0 && hp_ > 0)
        hp_ = std::clamp(hp_ + stats_[index(Stat::Hp)] - oldMaxHp, 1, stats_[index(Stat::Hp)]);
}

}
