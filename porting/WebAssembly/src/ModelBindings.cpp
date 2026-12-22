#include "Bindings.hpp"

namespace pokejs {

std::shared_ptr<PokemonHandle> ownedPokemon(Game game, Pokemon pokemon) {
    auto held = std::make_shared<Pokemon>(std::move(pokemon));
    return std::make_shared<PokemonHandle>(std::move(game), [held]() -> Pokemon& { return *held; });
}

std::shared_ptr<PokemonHandle> maybePokemon(const Game& game, std::optional<Pokemon> pokemon) {
    if (!pokemon) return nullptr;
    return ownedPokemon(game, std::move(*pokemon));
}

std::shared_ptr<PokemonHandle> partySlot(Game game, std::shared_ptr<Trainer> trainer, std::size_t index) {
    auto out = std::make_shared<PokemonHandle>(std::move(game), [trainer, index]() -> Pokemon& {
        if (index >= trainer->party().size()) throw std::out_of_range("party slot is empty");
        return trainer->partyMember(index);
    });
    out->get();
    return out;
}

val pokemonList(const Game& game, const std::vector<Pokemon>& list) {
    val out = val::array();
    for (const Pokemon& pokemon : list) out.call<void>("push", val(ownedPokemon(game, pokemon)));
    return out;
}

namespace {

namespace em = emscripten;

template <auto Method>
val read(const PokemonHandle& self) {
    return toJs(std::invoke(Method, std::as_const(self.get())));
}

template <typename T, auto Method>
val readRef(const Ref<T>& self) {
    return toJs(std::invoke(Method, std::as_const(self.get())));
}

template <auto Method>
val readTrainer(const TrainerHandle& self) {
    return toJs(std::invoke(Method, std::as_const(*self.trainer)));
}

template <auto Method>
val readPlayer(const PlayerHandle& self) {
    return toJs(std::invoke(Method, std::as_const(self.get())));
}

template <auto Method>
val readNpc(const NpcHandle& self) {
    return toJs(std::invoke(Method, std::as_const(self.get())));
}

template <typename T, typename Owner>
std::shared_ptr<Ref<T>> child(const Game& game, const Owner& owner, T& member) {
    return std::make_shared<Ref<T>>(Ref<T>{game, std::shared_ptr<T>(owner, std::addressof(member))});
}

void bindPokemon() {
    auto pokemon = handleClass<PokemonHandle>("Pokemon");
    pokemon.property("nickname", &read<&Pokemon::nickname>)
        .property("gender", &read<&Pokemon::gender>)
        .property("abilityId", &read<&Pokemon::abilityId>)
        .property("ownerId", &read<&Pokemon::ownerId>)
        .property("originalTrainerId", &read<&Pokemon::originalTrainerId>)
        .property("level", &read<&Pokemon::level>)
        .property("maxLevel", &read<&Pokemon::maxLevel>)
        .property("experience", &read<&Pokemon::experience>)
        .property("experienceForNextLevel", &read<&Pokemon::experienceForNextLevel>)
        .property("ivs", &read<&Pokemon::ivs>)
        .property("evs", &read<&Pokemon::evs>)
        .property("stats", &read<&Pokemon::stats>)
        .property("maxHp", &read<&Pokemon::maxHp>)
        .property("hp", &read<&Pokemon::hp>)
        .property("isFainted", &read<&Pokemon::isFainted>)
        .property("status", &read<&Pokemon::status>)
        .property("statusCounter", &read<&Pokemon::statusCounter>)
        .property("moves", &read<&Pokemon::moves>)
        .property("isTransformed", &read<&Pokemon::isTransformed>)
        .property("isBattleForm", &read<&Pokemon::isBattleForm>)
        .property("transformState", &read<&Pokemon::transformState>)
        .property("pendingMoves", &read<&Pokemon::pendingMoves>)
        .property("totalEvs", &read<&Pokemon::totalEvs>)
        .property("heldItemId", &read<&Pokemon::heldItemId>)
        .property("friendship", &read<&Pokemon::friendship>)
        .property("shiny", &read<&Pokemon::shiny>)
        .property("isEgg", &read<&Pokemon::isEgg>)
        .property("eggSteps", &read<&Pokemon::eggSteps>)
        .property("species", &read<&Pokemon::species>)
        .property("baseSpecies", &read<&Pokemon::baseSpecies>)
        .property("nature", &read<&Pokemon::nature>);

    pokemon
        .function("copy", +[](const PokemonHandle& s) { return ownedPokemon(s.game(), s.get()); })
        .function("setNickname", +[](PokemonHandle& s, std::string v) { s.get().setNickname(std::move(v)); })
        .function("setOwner", +[](PokemonHandle& s, std::string v) { s.get().setOwner(std::move(v)); })
        .function("stat", +[](const PokemonHandle& s, val stat) { return s.get().stat(statFrom(stat)); })
        .function("takeDamage", +[](PokemonHandle& s, int v) { return s.get().takeDamage(v); })
        .function("heal", +[](PokemonHandle& s, int v) { return s.get().heal(v); })
        .function("revive", +[](PokemonHandle& s, int hp) { s.get().revive(hp); })
        .function("restoreFully", +[](PokemonHandle& s) { s.get().restoreFully(); })
        .function("canHaveStatus", +[](const PokemonHandle& s, val status) {
            return s.get().canHaveStatus(statusFrom(status));
        })
        .function("setStatus", +[](PokemonHandle& s, val status, val counter) {
            return s.get().setStatus(statusFrom(status), intFrom(counter, 0));
        })
        .function("setStatusCounter", +[](PokemonHandle& s, int v) { s.get().setStatusCounter(v); })
        .function("clearStatus", +[](PokemonHandle& s) { s.get().clearStatus(); })
        .function("transformInto", +[](PokemonHandle& s, const PokemonHandle& target, int pp) {
            s.get().transformInto(target.get(), pp);
        })
        .function("overrideMove", +[](PokemonHandle& s, unsigned slot, std::string move, int pp) {
            s.get().overrideMove(slot, move, pp);
        })
        .function("assumeForm", +[](PokemonHandle& s, std::string speciesId) {
            s.get().assumeForm(s.game()->data().species(speciesId));
        })
        .function("revertTransform", +[](PokemonHandle& s) { s.get().revertTransform(); })
        .function("knowsMove", +[](const PokemonHandle& s, std::string move) { return s.get().knowsMove(move); })
        .function("hasFreeMoveSlot", +[](const PokemonHandle& s) { return s.get().hasFreeMoveSlot(); })
        .function("learnMove", +[](PokemonHandle& s, std::string move) { return s.get().learnMove(move); })
        .function("replaceMove", +[](PokemonHandle& s, unsigned slot, std::string move) {
            s.get().replaceMove(slot, move);
        })
        .function("canForgetMove", +[](const PokemonHandle& s, unsigned slot) { return s.get().canForgetMove(slot); })
        .function("usePp", +[](PokemonHandle& s, unsigned slot) { return s.get().usePp(slot); })
        .function("restorePp", +[](PokemonHandle& s, unsigned slot, int amount) {
            return s.get().restorePp(slot, amount);
        })
        .function("learnPendingMove", +[](PokemonHandle& s, std::string move, unsigned slot) {
            s.get().learnPendingMove(move, slot);
        })
        .function("discardPendingMove", +[](PokemonHandle& s, std::string move) { s.get().discardPendingMove(move); })
        .function("gainExperience", +[](PokemonHandle& s, int amount) { return toJs(s.get().gainExperience(amount)); })
        .function("addEv", +[](PokemonHandle& s, val stat, int amount) {
            return s.get().addEv(statFrom(stat), amount);
        })
        .function("ev", +[](const PokemonHandle& s, val stat) { return s.get().ev(statFrom(stat)); })
        .function("raiseMaxPp", +[](PokemonHandle& s, unsigned slot, int maxUps, int percent) {
            return s.get().raiseMaxPp(slot, maxUps, percent);
        })
        .function("relearnableMoves", +[](const PokemonHandle& s) { return toJs(s.get().relearnableMoves()); })
        .function("setHeldItem", +[](PokemonHandle& s, std::string item) { s.get().setHeldItem(std::move(item)); })
        .function("stepEgg", +[](PokemonHandle& s, int steps) { return s.get().stepEgg(steps); })
        .function("changeFriendship", +[](PokemonHandle& s, int delta) { s.get().changeFriendship(delta); })
        .function("levelEvolution", +[](const PokemonHandle& s) { return toJs(s.get().levelEvolution()); })
        .function("itemEvolution", +[](const PokemonHandle& s, std::string item) {
            return toJs(s.get().itemEvolution(item));
        })
        .function("friendshipEvolution", +[](const PokemonHandle& s, std::string period) {
            return toJs(s.get().friendshipEvolution(period));
        })
        .function("tradeEvolution", +[](const PokemonHandle& s) { return toJs(s.get().tradeEvolution()); })
        .function("evolveTo", +[](PokemonHandle& s, std::string species) { s.get().evolveTo(species); })
        .function("snapshot", +[](const PokemonHandle& s) { return toJs(s.get().snapshot()); });
}

void bindContainers() {
    using BagRef = Ref<Bag>;
    handleClass<BagRef>("Bag")
        .property("ownerId", &readRef<Bag, &Bag::ownerId>,
                  +[](BagRef& s, std::string id) { s.get().setOwnerId(std::move(id)); })
        .property("empty", &readRef<Bag, &Bag::empty>)
        .function("add", +[](BagRef& s, std::string item, val quantity) {
            return s.get().add(item, intFrom(quantity, 1));
        })
        .function("canAdd", +[](const BagRef& s, std::string item, val quantity) {
            return s.get().canAdd(item, intFrom(quantity, 1));
        })
        .function("remove", +[](BagRef& s, std::string item, val quantity) {
            return s.get().remove(item, intFrom(quantity, 1));
        })
        .function("count", +[](const BagRef& s, std::string item) { return s.get().count(item); })
        .function("has", +[](const BagRef& s, std::string item) { return s.get().has(item); })
        .function("pocket", +[](const BagRef& s, std::string category) {
            const auto found = itemCategoryFromId(category);
            if (!found) throw std::invalid_argument("unknown item category: " + category);
            return toJs(s.get().pocket(*found));
        })
        .function("entries", +[](const BagRef& s) { return toJs(s.get().entries()); });

    using DexRef = Ref<Pokedex>;
    handleClass<DexRef>("Pokedex")
        .property("ownerId", &readRef<Pokedex, &Pokedex::ownerId>)
        .property("seenCount", &readRef<Pokedex, &Pokedex::seenCount>)
        .property("caughtCount", &readRef<Pokedex, &Pokedex::caughtCount>)
        .property("totalSpecies", &readRef<Pokedex, &Pokedex::totalSpecies>)
        .function("status", +[](const DexRef& s, std::string species) { return toJs(s.get().status(species)); })
        .function("markSeen", +[](DexRef& s, std::string species) { return s.get().markSeen(species); })
        .function("markCaught", +[](DexRef& s, std::string species) { return s.get().markCaught(species); })
        .function("entries", +[](const DexRef& s) { return toJs(s.get().entries()); });

    using PcRef = Ref<PcStorage>;
    handleClass<PcRef>("PcStorage")
        .property("ownerId", &readRef<PcStorage, &PcStorage::ownerId>)
        .property("boxCount", &readRef<PcStorage, &PcStorage::boxCount>)
        .property("boxSize", &readRef<PcStorage, &PcStorage::boxSize>)
        .property("count", &readRef<PcStorage, &PcStorage::count>)
        .property("isFull", &readRef<PcStorage, &PcStorage::isFull>)
        .function("countInBox", +[](const PcRef& s, unsigned box) {
            return static_cast<unsigned>(s.get().countInBox(box));
        })
        .function("deposit", +[](PcRef& s, const PokemonHandle& pokemon, val box) {
            Pokemon copy = pokemon.get();
            return toJs(isMissing(box) ? s.get().deposit(std::move(copy))
                                       : s.get().deposit(std::move(copy), box.as<unsigned>()));
        })
        .function("depositAt", +[](PcRef& s, const PokemonHandle& pokemon, unsigned box, unsigned slot) {
            Pokemon copy = pokemon.get();
            return s.get().depositAt(std::move(copy), box, slot);
        })
        .function("withdraw", +[](PcRef& s, unsigned box, unsigned slot) {
            return maybePokemon(s.game, s.get().withdraw(box, slot));
        })
        .function("at", +[](const PcRef& s, unsigned box, unsigned slot) -> std::shared_ptr<PokemonHandle> {
            const auto found = std::as_const(s.get()).at(box, slot);
            if (!found) return nullptr;
            return ownedPokemon(s.game, found->get());
        });

    using CareRef = Ref<DayCare>;
    handleClass<CareRef>("DayCare")
        .class_property("CAPACITY", +[] { return static_cast<unsigned>(DayCare::kCapacity); })
        .property("pokemon", +[](const CareRef& s) { return pokemonList(s.game, s.get().pokemon()); })
        .property("full", &readRef<DayCare, &DayCare::full>)
        .property("empty", &readRef<DayCare, &DayCare::empty>)
        .property("steps", &readRef<DayCare, &DayCare::steps>,
                  +[](CareRef& s, int steps) { s.get().setSteps(steps); })
        .property("hasEgg", &readRef<DayCare, &DayCare::hasEgg>)
        .property("egg", +[](const CareRef& s) { return maybePokemon(s.game, s.get().egg()); })
        .function("add", +[](CareRef& s, const PokemonHandle& pokemon) {
            Pokemon copy = pokemon.get();
            s.get().add(std::move(copy));
        })
        .function("take", +[](CareRef& s, unsigned slot) { return ownedPokemon(s.game, s.get().take(slot)); })
        .function("setEgg", +[](CareRef& s, const PokemonHandle& egg) {
            Pokemon copy = egg.get();
            s.get().setEgg(std::move(copy));
        })
        .function("takeEgg", +[](CareRef& s) {
            if (!s.get().hasEgg()) throw std::invalid_argument("there is no egg");
            return ownedPokemon(s.game, s.get().takeEgg());
        });
}

void bindTrainers() {
    handleClass<TrainerHandle>("Trainer")
        .property("id", &readTrainer<&Trainer::id>)
        .property("gender", &readTrainer<&Trainer::gender>,
                  +[](TrainerHandle& s, val v) { s.trainer->setGender(genderFrom(v)); })
        .property("bag", +[](const TrainerHandle& s) { return child(s.game, s.trainer, s.trainer->bag()); })
        .property("money", &readTrainer<&Trainer::money>)
        .property("party", +[](const TrainerHandle& s) {
            val out = val::array();
            for (std::size_t i = 0; i < s.trainer->party().size(); ++i)
                out.call<void>("push", val(partySlot(s.game, s.trainer, i)));
            return out;
        })
        .property("partyFull", &readTrainer<&Trainer::partyFull>)
        .property("ableCount", &readTrainer<&Trainer::ableCount>)
        .property("hasAblePokemon", &readTrainer<&Trainer::hasAblePokemon>)
        .function("addMoney", +[](TrainerHandle& s, int v) { s.trainer->addMoney(v); })
        .function("spendMoney", +[](TrainerHandle& s, int v) { return s.trainer->spendMoney(v); })
        .function("partyMember", +[](const TrainerHandle& s, unsigned i) { return partySlot(s.game, s.trainer, i); })
        .function("addToParty", +[](TrainerHandle& s, const PokemonHandle& pokemon) {
            Pokemon copy = pokemon.get();
            return s.trainer->addToParty(std::move(copy));
        })
        .function("removeFromParty", +[](TrainerHandle& s, unsigned i) {
            if (i >= s.trainer->party().size()) throw std::out_of_range("party slot is empty");
            return ownedPokemon(s.game, s.trainer->removeFromParty(i));
        })
        .function("swapParty", +[](TrainerHandle& s, unsigned a, unsigned b) { s.trainer->swapParty(a, b); })
        .function("firstAbleIndex", +[](const TrainerHandle& s) { return toJs(s.trainer->firstAbleIndex()); })
        .function("healAll", +[](TrainerHandle& s) { s.trainer->healAll(); });

    em::class_<PlayerHandle, em::base<TrainerHandle>>("Player")
        .smart_ptr<std::shared_ptr<PlayerHandle>>("Player")
        .property("name", &readPlayer<&Player::name>)
        .property("pokedex", +[](const PlayerHandle& s) { return child(s.game, s.player, s.get().pokedex()); })
        .property("dayCare", +[](const PlayerHandle& s) { return child(s.game, s.player, s.get().dayCare()); })
        .property("pc", +[](const PlayerHandle& s) { return child(s.game, s.player, s.get().pc()); })
        .property("badges", &readPlayer<&Player::badges>)
        .property("location", &readPlayer<&Player::location>,
                  +[](PlayerHandle& s, val v) { s.get().setLocation(locationFrom(v)); })
        .property("facing", &readPlayer<&Player::facing>,
                  +[](PlayerHandle& s, val v) { s.get().setFacing(directionFrom(v)); })
        .property("front", &readPlayer<&Player::front>)
        .property("visitedMaps", &readPlayer<&Player::visitedMaps>)
        .property("repelSteps", &readPlayer<&Player::repelSteps>,
                  +[](PlayerHandle& s, int v) { s.get().setRepelSteps(v); })
        .property("lastCenter", &readPlayer<&Player::lastCenter>,
                  +[](PlayerHandle& s, val v) { s.get().setLastCenter(locationFrom(v)); })
        .property("flags", &readPlayer<&Player::flags>)
        .property("tileChanges", &readPlayer<&Player::tileChanges>)
        .function("receivePokemon", +[](PlayerHandle& s, const PokemonHandle& pokemon) {
            Pokemon copy = pokemon.get();
            return toJs(s.get().receivePokemon(std::move(copy)));
        })
        .function("depositToPc", +[](PlayerHandle& s, unsigned i) { return s.get().depositToPc(i); })
        .function("withdrawFromPc", +[](PlayerHandle& s, unsigned box, unsigned slot) {
            return s.get().withdrawFromPc(box, slot);
        })
        .function("addBadge", +[](PlayerHandle& s, std::string v) { s.get().addBadge(std::move(v)); })
        .function("hasBadge", +[](const PlayerHandle& s, std::string v) { return s.get().hasBadge(v); })
        .function("hasVisited", +[](const PlayerHandle& s, std::string v) { return s.get().hasVisited(v); })
        .function("markVisited", +[](PlayerHandle& s, std::string v) { s.get().markVisited(std::move(v)); })
        .function("hasFlag", +[](const PlayerHandle& s, std::string v) { return s.get().hasFlag(v); })
        .function("setFlag", +[](PlayerHandle& s, std::string v) { s.get().setFlag(std::move(v)); })
        .function("clearFlag", +[](PlayerHandle& s, std::string v) { s.get().clearFlag(v); })
        .function("changeTile", +[](PlayerHandle& s, val v) { s.get().changeTile(tileChangeFrom(v)); });

    em::class_<NpcHandle, em::base<TrainerHandle>>("Npc")
        .smart_ptr<std::shared_ptr<NpcHandle>>("Npc")
        .property("nameKey", &readNpc<&Npc::nameKey>)
        .property("trainerClass", &readNpc<&Npc::trainerClass>)
        .property("reward", &readNpc<&Npc::reward>)
        .property("aiId", &readNpc<&Npc::aiId>)
        .property("activePerSide", &readNpc<&Npc::activePerSide>)
        .function("dialogueKey", +[](const NpcHandle& s, std::string line) { return toJs(s.get().dialogueKey(line)); });

    using StateRef = Ref<GameState>;
    handleClass<StateRef>("GameState")
        .property("player", +[](const StateRef& s) {
            return std::make_shared<PlayerHandle>(s.game, std::shared_ptr<Player>(s.ptr, std::addressof(s.get().player())));
        })
        .property("playTimeSeconds", &readRef<GameState, &GameState::playTimeSeconds>)
        .property("gameSeconds", &readRef<GameState, &GameState::gameSeconds>,
                  +[](StateRef& s, double v) { s.get().setGameSeconds(static_cast<long long>(v)); })
        .property("settings", &readRef<GameState, &GameState::settings>)
        .function("addPlayTime", +[](StateRef& s, double v) { s.get().addPlayTime(static_cast<long long>(v)); })
        .function("setting", +[](const StateRef& s, std::string key, val fallback) {
            const std::optional<std::string> found = s.get().setting(key);
            if (found) return toJs(*found);
            return isMissing(fallback) ? val::null() : fallback;
        })
        .function("setSetting", +[](StateRef& s, std::string key, std::string value) {
            s.get().setSetting(std::move(key), std::move(value));
        })
        .function("clearSetting", +[](StateRef& s, std::string key) { s.get().clearSetting(key); });
}

}

EMSCRIPTEN_BINDINGS(pokelib_model) {
    bindPokemon();
    bindContainers();
    bindTrainers();
}

}
