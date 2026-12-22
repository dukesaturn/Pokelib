#include "pokelib/model/Trainer.hpp"

#include <algorithm>
#include <random>
#include <stdexcept>

#include "pokelib/interfaces/IDataRepository.hpp"

namespace pokelib {

namespace {

std::string generateTrainerNumber() {
    static thread_local std::mt19937_64 engine{std::random_device{}()};
    std::uniform_int_distribution<int> digit(0, 9);
    std::string number(Player::kTrainerNumberLength, '0');
    for (auto& character : number) character = static_cast<char>('0' + digit(engine));
    return number;
}

}

Trainer::Trainer(const IDataRepository& data, TrainerId id)
    : data_(data), id_(id), bag_(data, id) {}

void Trainer::setGender(Gender gender) {
    if (gender == Gender::Genderless) throw std::invalid_argument("a trainer is male or female");
    gender_ = gender;
}

void Trainer::addMoney(int amount) {
    if (amount < 0) throw std::invalid_argument("amount must not be negative");
    money_ += amount;
}

bool Trainer::spendMoney(int amount) {
    if (amount < 0) throw std::invalid_argument("amount must not be negative");
    if (amount > money_) return false;
    money_ -= amount;
    return true;
}

Pokemon& Trainer::partyMember(std::size_t index) { return party_.at(index); }

bool Trainer::partyFull() const noexcept {
    return static_cast<int>(party_.size()) >= data_.get().gameConfig().maxPartySize;
}

bool Trainer::addToParty(Pokemon&& pokemon) {
    if (partyFull()) return false;
    pokemon.setOwner(id_);
    pokemon.setOriginalTrainer(id_, {});
    party_.push_back(std::move(pokemon));
    return true;
}

Pokemon Trainer::removeFromParty(std::size_t index) {
    if (index >= party_.size()) throw std::out_of_range("party index out of range");
    Pokemon out = std::move(party_[index]);
    party_.erase(party_.begin() + static_cast<std::ptrdiff_t>(index));
    return out;
}

void Trainer::swapParty(std::size_t first, std::size_t second) {
    if (first >= party_.size() || second >= party_.size())
        throw std::out_of_range("party index out of range");
    std::swap(party_[first], party_[second]);
}

std::optional<std::size_t> Trainer::firstAbleIndex() const {
    for (std::size_t i = 0; i < party_.size(); ++i)
        if (!party_[i].isFainted()) return i;
    return std::nullopt;
}

int Trainer::ableCount() const {
    int count = 0;
    for (const auto& pokemon : party_)
        if (!pokemon.isFainted()) ++count;
    return count;
}

void Trainer::healAll() {
    for (auto& pokemon : party_) {
        if (pokemon.isFainted()) pokemon.revive(1);
        pokemon.restoreFully();
    }
}

Player::Player(const IDataRepository& data, TrainerId id, std::string name)
    : Trainer(data, id), name_(std::move(name)), trainerNumber_(generateTrainerNumber()), pokedex_(data, id), pc_(data, id), pcItems_(data, id),
      obedienceLevel_(data.gameConfig().baseObedienceLevel),
      dayCare_(static_cast<std::size_t>(data.gameConfig().dayCareCapacity)) {
    location_.mapId = data.worldConfig().startMap;
    location_.position = data.worldConfig().startPosition;
    visitedMaps_.insert(location_.mapId);
}

bool Player::setTrainerNumber(std::string number) {
    if (number.size() != kTrainerNumberLength ||
        !std::all_of(number.begin(), number.end(), [](char c) { return c >= '0' && c <= '9'; }))
        return false;
    trainerNumber_ = std::move(number);
    return true;
}

void Player::changeTile(TileChange change) {
    for (auto& existing : tileChanges_)
        if (existing.mapId == change.mapId && existing.position == change.position) {
            existing.tileId = std::move(change.tileId);
            return;
        }
    tileChanges_.push_back(std::move(change));
}

ReceiveDestination Player::receivePokemon(Pokemon&& pokemon) {
    pokemon.setOriginalTrainer(name_, trainerNumber_);
    const std::string speciesId = pokemon.species().id;
    ReceiveDestination destination = ReceiveDestination::None;
    if (addToParty(std::move(pokemon))) {
        destination = ReceiveDestination::Party;
    } else if (pc_.deposit(std::move(pokemon))) {
        destination = ReceiveDestination::Pc;
    }
    if (destination != ReceiveDestination::None) pokedex_.markCaught(speciesId);
    return destination;
}

bool Player::depositToPc(std::size_t partyIndex) {
    if (partyIndex >= party().size()) throw std::out_of_range("party index out of range");
    if (party().size() == 1 || pc_.isFull()) return false;
    if (!party()[partyIndex].isFainted() && ableCount() == 1) return false;
    return pc_.deposit(removeFromParty(partyIndex)).has_value();
}

bool Player::withdrawFromPc(std::size_t box, std::size_t slot) {
    if (partyFull()) return false;
    auto pokemon = pc_.withdraw(box, slot);
    if (!pokemon) return false;
    return addToParty(std::move(*pokemon));
}

void Player::addBadge(std::string badgeId) { badges_.insert(std::move(badgeId)); }

bool Player::hasBadge(const std::string& badgeId) const { return badges_.contains(badgeId); }

Npc::Npc(const IDataRepository& data, const TrainerData& trainerData)
    : Trainer(data, trainerData.id),
      nameKey_(trainerData.nameKey),
      trainerClass_(trainerData.trainerClass),
      reward_(trainerData.reward),
      aiId_(trainerData.aiId),
      activePerSide_(trainerData.activePerSide),
      dialogue_(trainerData.dialogue) {
    setGender(trainerData.gender);
}

std::optional<std::string> Npc::dialogueKey(const std::string& line) const {
    auto it = dialogue_.find(line);
    if (it == dialogue_.end()) return std::nullopt;
    return it->second;
}

}
