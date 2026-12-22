#include "Bindings.hpp"

namespace pokepy {
namespace {

Trainer& asTrainer(const py::object& self) { return self.cast<Trainer&>(); }

void bindPokemon(py::module_& m) {
    py::class_<MoveSlot>(m, "MoveSlot")
        .def(py::init([](std::string moveId, int pp, int maxPp, int ppUps) {
                 return MoveSlot{std::move(moveId), pp, maxPp, ppUps};
             }),
             py::arg("move_id"), py::arg("pp"), py::arg("max_pp"), py::arg("pp_ups") = 0)
        .def_readwrite("move_id", &MoveSlot::moveId)
        .def_readwrite("pp", &MoveSlot::pp)
        .def_readwrite("max_pp", &MoveSlot::maxPp)
        .def_readwrite("pp_ups", &MoveSlot::ppUps);

    py::class_<PokemonState>(m, "PokemonState")
        .def(py::init<>())
        .def_readwrite("species_id", &PokemonState::speciesId)
        .def_readwrite("nickname", &PokemonState::nickname)
        .def_readwrite("level", &PokemonState::level)
        .def_readwrite("experience", &PokemonState::experience)
        .def_readwrite("nature_id", &PokemonState::natureId)
        .def_readwrite("ivs", &PokemonState::ivs)
        .def_readwrite("evs", &PokemonState::evs)
        .def_readwrite("hp", &PokemonState::hp)
        .def_readwrite("status", &PokemonState::status)
        .def_readwrite("status_counter", &PokemonState::statusCounter)
        .def_readwrite("moves", &PokemonState::moves)
        .def_readwrite("held_item_id", &PokemonState::heldItemId)
        .def_readwrite("gender", &PokemonState::gender)
        .def_readwrite("ability_id", &PokemonState::abilityId)
        .def_readwrite("friendship", &PokemonState::friendship)
        .def_readwrite("owner_id", &PokemonState::ownerId)
        .def_readwrite("original_trainer_id", &PokemonState::originalTrainerId)
        .def_readwrite("original_trainer_name", &PokemonState::originalTrainerName)
        .def_readwrite("original_trainer_number", &PokemonState::originalTrainerNumber)
        .def_readwrite("shiny", &PokemonState::shiny)
        .def_readwrite("egg_steps", &PokemonState::eggSteps)
        .def_readwrite("pending_moves", &PokemonState::pendingMoves);

    py::class_<TransformState>(m, "TransformState")
        .def_property_readonly("species", [](const TransformState& self) -> const SpeciesData& {
            return self.species.get();
        }, py::return_value_policy::reference_internal)
        .def_readonly("stats", &TransformState::stats)
        .def_readonly("ability_id", &TransformState::abilityId)
        .def_readonly("moves", &TransformState::moves)
        .def_readonly("battle_form", &TransformState::battleForm);

    py::class_<LevelUpResult>(m, "LevelUpResult")
        .def_readonly("levels_gained", &LevelUpResult::levelsGained)
        .def_readonly("new_level", &LevelUpResult::newLevel)
        .def_readonly("learned_moves", &LevelUpResult::learnedMoves)
        .def_readonly("pending_moves", &LevelUpResult::pendingMoves);

    py::class_<PokemonRef> pokemon(m, "Pokemon");

    const auto read = [&pokemon](const char* name, auto method) {
        pokemon.def_property_readonly(name, [method](const PokemonRef& self) {
            return std::invoke(method, std::as_const(self.get()));
        });
    };
    read("nickname", &Pokemon::nickname);
    read("gender", &Pokemon::gender);
    read("ability_id", &Pokemon::abilityId);
    read("owner_id", &Pokemon::ownerId);
    read("original_trainer_id", &Pokemon::originalTrainerId);
    read("original_trainer_name", &Pokemon::originalTrainerName);
    read("original_trainer_number", &Pokemon::originalTrainerNumber);
    read("level", &Pokemon::level);
    read("max_level", &Pokemon::maxLevel);
    read("experience", &Pokemon::experience);
    read("experience_for_next_level", &Pokemon::experienceForNextLevel);
    read("ivs", &Pokemon::ivs);
    read("evs", &Pokemon::evs);
    read("stats", &Pokemon::stats);
    read("max_hp", &Pokemon::maxHp);
    read("hp", &Pokemon::hp);
    read("is_fainted", &Pokemon::isFainted);
    read("status", &Pokemon::status);
    read("status_counter", &Pokemon::statusCounter);
    read("moves", &Pokemon::moves);
    read("is_transformed", &Pokemon::isTransformed);
    read("is_battle_form", &Pokemon::isBattleForm);
    read("pending_moves", &Pokemon::pendingMoves);
    read("total_evs", &Pokemon::totalEvs);
    read("held_item_id", &Pokemon::heldItemId);
    read("friendship", &Pokemon::friendship);
    read("shiny", &Pokemon::shiny);
    read("is_egg", &Pokemon::isEgg);
    read("egg_steps", &Pokemon::eggSteps);

    pokemon
        .def_property_readonly("species", [](const PokemonRef& self) {
            return py::cast(self.get().species(), py::return_value_policy::reference_internal, self.owner());
        })
        .def_property_readonly("transform_state", [](const PokemonRef& self) -> py::object {
            const auto& state = self.get().transformState();
            if (!state) return py::none();
            py::object out = py::cast(*state, py::return_value_policy::copy);
            py::detail::keep_alive_impl(out, self.owner());
            return out;
        })
        .def_property_readonly("base_species", [](const PokemonRef& self) {
            return py::cast(self.get().baseSpecies(), py::return_value_policy::reference_internal, self.owner());
        })
        .def_property_readonly("nature", [](const PokemonRef& self) {
            return py::cast(self.get().nature(), py::return_value_policy::reference_internal, self.owner());
        })
        .def("copy", [](const PokemonRef& self) { return PokemonRef::owned(self.get(), self.owner()); })
        .def("set_nickname", [](PokemonRef& self, std::string name) { self.get().setNickname(std::move(name)); }, py::arg("name"))
        .def("set_owner", [](PokemonRef& self, std::string id) { self.get().setOwner(std::move(id)); }, py::arg("id"))
        .def("set_original_trainer", [](PokemonRef& self, std::string name, std::string number) {
            self.get().setOriginalTrainer(std::move(name), std::move(number));
        }, py::arg("name"), py::arg("number"))
        .def("stat", [](const PokemonRef& self, Stat stat) { return self.get().stat(stat); }, py::arg("stat"))
        .def("take_damage", [](PokemonRef& self, int amount) { return self.get().takeDamage(amount); }, py::arg("amount"))
        .def("heal", [](PokemonRef& self, int amount) { return self.get().heal(amount); }, py::arg("amount"))
        .def("revive", [](PokemonRef& self, int hp) { self.get().revive(hp); }, py::arg("hp"))
        .def("restore_fully", [](PokemonRef& self) { self.get().restoreFully(); })
        .def("can_have_status", [](const PokemonRef& self, Status status) { return self.get().canHaveStatus(status); }, py::arg("status"))
        .def("set_status", [](PokemonRef& self, Status status, int counter) {
            return self.get().setStatus(status, counter);
        }, py::arg("status"), py::arg("counter") = 0)
        .def("set_status_counter", [](PokemonRef& self, int counter) { self.get().setStatusCounter(counter); }, py::arg("counter"))
        .def("clear_status", [](PokemonRef& self) { self.get().clearStatus(); })
        .def("transform_into", [](PokemonRef& self, const PokemonRef& target, int pp) {
            self.get().transformInto(target.get(), pp);
        }, py::arg("target"), py::arg("pp"))
        .def("override_move", [](PokemonRef& self, std::size_t slot, const std::string& move, int pp) {
            self.get().overrideMove(slot, move, pp);
        }, py::arg("slot"), py::arg("move"), py::arg("pp"))
        .def("assume_form", [](PokemonRef& self, const SpeciesData& form) { self.get().assumeForm(form); }, py::arg("form"))
        .def("revert_transform", [](PokemonRef& self) { self.get().revertTransform(); })
        .def("knows_move", [](const PokemonRef& self, const std::string& move) { return self.get().knowsMove(move); }, py::arg("move"))
        .def("can_learn_by_machine", [](const PokemonRef& self, const std::string& move) {
            return self.get().canLearnByMachine(move);
        }, py::arg("move"))
        .def("has_free_move_slot", [](const PokemonRef& self) { return self.get().hasFreeMoveSlot(); })
        .def("learn_move", [](PokemonRef& self, const std::string& move) { return self.get().learnMove(move); }, py::arg("move"))
        .def("replace_move", [](PokemonRef& self, std::size_t slot, const std::string& move) {
            self.get().replaceMove(slot, move);
        }, py::arg("slot"), py::arg("move"))
        .def("can_forget_move", [](const PokemonRef& self, std::size_t slot) { return self.get().canForgetMove(slot); }, py::arg("slot"))
        .def("use_pp", [](PokemonRef& self, std::size_t slot) { return self.get().usePp(slot); }, py::arg("slot"))
        .def("restore_pp", [](PokemonRef& self, std::size_t slot, int amount) {
            return self.get().restorePp(slot, amount);
        }, py::arg("slot"), py::arg("amount"))
        .def("learn_pending_move", [](PokemonRef& self, const std::string& move, std::size_t slot) {
            self.get().learnPendingMove(move, slot);
        }, py::arg("move"), py::arg("slot"))
        .def("discard_pending_move", [](PokemonRef& self, const std::string& move) {
            self.get().discardPendingMove(move);
        }, py::arg("move"))
        .def("gain_experience", [](PokemonRef& self, int amount) { return self.get().gainExperience(amount); }, py::arg("amount"))
        .def("add_ev", [](PokemonRef& self, Stat stat, int amount) { return self.get().addEv(stat, amount); }, py::arg("stat"), py::arg("amount"))
        .def("ev", [](const PokemonRef& self, Stat stat) { return self.get().ev(stat); }, py::arg("stat"))
        .def("raise_max_pp", [](PokemonRef& self, std::size_t slot, int maxUps, int percent) {
            return self.get().raiseMaxPp(slot, maxUps, percent);
        }, py::arg("slot"), py::arg("max_ups"), py::arg("percent"))
        .def("relearnable_moves", [](const PokemonRef& self) { return self.get().relearnableMoves(); })
        .def("set_held_item", [](PokemonRef& self, std::string item) { self.get().setHeldItem(std::move(item)); }, py::arg("item"))
        .def("step_egg", [](PokemonRef& self, int steps) { return self.get().stepEgg(steps); }, py::arg("steps"))
        .def("change_friendship", [](PokemonRef& self, int delta) { self.get().changeFriendship(delta); }, py::arg("delta"))
        .def("level_evolution", [](const PokemonRef& self) { return self.get().levelEvolution(); })
        .def("item_evolution", [](const PokemonRef& self, const std::string& item) {
            return self.get().itemEvolution(item);
        }, py::arg("item"))
        .def("friendship_evolution", [](const PokemonRef& self, const std::string& period) {
            return self.get().friendshipEvolution(period);
        }, py::arg("period"))
        .def("trade_evolution", [](const PokemonRef& self) { return self.get().tradeEvolution(); })
        .def("evolve_to", [](PokemonRef& self, const std::string& species) { self.get().evolveTo(species); }, py::arg("species"))
        .def("snapshot", [](const PokemonRef& self) { return self.get().snapshot(); });
}

void bindContainers(py::module_& m) {
    py::class_<Bag>(m, "Bag")
        .def(py::init<const IDataRepository&, std::string>(), py::arg("data"), py::arg("owner_id") = "",
             py::keep_alive<1, 2>())
        .def_property("owner_id", &Bag::ownerId, &Bag::setOwnerId)
        .def("add", [](Bag& self, const std::string& item, int quantity) { return self.add(item, quantity); },
             py::arg("item_id"), py::arg("quantity") = 1)
        .def("can_add", [](const Bag& self, const std::string& item, int quantity) { return self.canAdd(item, quantity); },
             py::arg("item_id"), py::arg("quantity") = 1)
        .def("remove", [](Bag& self, const std::string& item, int quantity) { return self.remove(item, quantity); },
             py::arg("item_id"), py::arg("quantity") = 1)
        .def("count", [](const Bag& self, const std::string& item) { return self.count(item); }, py::arg("item"))
        .def("has", [](const Bag& self, const std::string& item) { return self.has(item); }, py::arg("item"))
        .def_property_readonly("empty", &Bag::empty)
        .def("pocket", &Bag::pocket, py::arg("category"))
        .def("entries", &Bag::entries);

    py::enum_<DexStatus>(m, "DexStatus")
        .value("UNSEEN", DexStatus::Unseen)
        .value("SEEN", DexStatus::Seen)
        .value("CAUGHT", DexStatus::Caught);

    py::class_<DexEntry>(m, "DexEntry")
        .def_readonly("dex_number", &DexEntry::dexNumber)
        .def_readonly("species_id", &DexEntry::speciesId)
        .def_readonly("status", &DexEntry::status);

    py::class_<Pokedex>(m, "Pokedex")
        .def(py::init<const IDataRepository&, std::string>(), py::arg("data"), py::arg("owner_id") = "",
             py::keep_alive<1, 2>())
        .def_property_readonly("owner_id", &Pokedex::ownerId)
        .def("status", [](const Pokedex& self, const std::string& species) { return self.status(species); }, py::arg("species"))
        .def("mark_seen", [](Pokedex& self, const std::string& species) { return self.markSeen(species); }, py::arg("species"))
        .def("mark_caught", [](Pokedex& self, const std::string& species) { return self.markCaught(species); }, py::arg("species"))
        .def_property_readonly("seen_count", &Pokedex::seenCount)
        .def_property_readonly("caught_count", &Pokedex::caughtCount)
        .def_property_readonly("total_species", &Pokedex::totalSpecies)
        .def("entries", &Pokedex::entries);

    py::class_<PcLocation>(m, "PcLocation")
        .def_readonly("box", &PcLocation::box)
        .def_readonly("slot", &PcLocation::slot);

    py::class_<PcStorage>(m, "PcStorage")
        .def(py::init<const IDataRepository&, std::string>(), py::arg("data"), py::arg("owner_id") = "",
             py::keep_alive<1, 2>())
        .def_property_readonly("owner_id", &PcStorage::ownerId)
        .def_property_readonly("box_count", &PcStorage::boxCount)
        .def_property_readonly("box_size", &PcStorage::boxSize)
        .def_property_readonly("count", &PcStorage::count)
        .def("count_in_box", &PcStorage::countInBox, py::arg("box"))
        .def_property_readonly("is_full", &PcStorage::isFull)
        .def("deposit", [](PcStorage& self, const PokemonRef& pokemon, std::optional<std::size_t> box) {
            Pokemon copy = pokemon.get();
            return box ? self.deposit(std::move(copy), *box) : self.deposit(std::move(copy));
        }, py::arg("pokemon"), py::arg("box") = py::none())
        .def("deposit_at", [](PcStorage& self, const PokemonRef& pokemon, std::size_t box, std::size_t slot) {
            Pokemon copy = pokemon.get();
            return self.depositAt(std::move(copy), box, slot);
        }, py::arg("pokemon"), py::arg("box"), py::arg("slot"))
        .def("withdraw", [](const py::object& self, std::size_t box, std::size_t slot) {
            return wrap(self.cast<PcStorage&>().withdraw(box, slot), self);
        }, py::arg("box"), py::arg("slot"))
        .def_property("current_box", &PcStorage::currentBox, &PcStorage::setCurrentBox)
        .def("at", [](const py::object& self, std::size_t box, std::size_t slot) -> py::object {
            const auto found = self.cast<const PcStorage&>().at(box, slot);
            if (!found) return py::none();
            return py::cast(PokemonRef::owned(found->get(), self));
        }, py::arg("box"), py::arg("slot"));

    py::class_<DayCare>(m, "DayCare")
        .def_property_readonly("capacity", &DayCare::capacity)
        .def_property_readonly("pokemon", [](const py::object& self) {
            return wrapAll(self.cast<const DayCare&>().pokemon(), self);
        })
        .def_property_readonly("full", &DayCare::full)
        .def_property_readonly("empty", &DayCare::empty)
        .def("add", [](DayCare& self, const PokemonRef& pokemon) {
            Pokemon copy = pokemon.get();
            self.add(std::move(copy));
        }, py::arg("pokemon"))
        .def("take", [](const py::object& self, std::size_t slot) {
            return PokemonRef::owned(self.cast<DayCare&>().take(slot), self);
        }, py::arg("slot"))
        .def_property("steps", &DayCare::steps, &DayCare::setSteps)
        .def_property_readonly("has_egg", &DayCare::hasEgg)
        .def_property_readonly("egg", [](const py::object& self) {
            return wrap(self.cast<const DayCare&>().egg(), self);
        })
        .def("set_egg", [](DayCare& self, const PokemonRef& egg) {
            Pokemon copy = egg.get();
            self.setEgg(std::move(copy));
        }, py::arg("egg"))
        .def("take_egg", [](const py::object& self) {
            DayCare& dayCare = self.cast<DayCare&>();
            if (!dayCare.hasEgg()) throw py::value_error("there is no egg");
            return PokemonRef::owned(dayCare.takeEgg(), self);
        });
}

void bindTrainers(py::module_& m) {
    const auto ref = py::return_value_policy::reference_internal;

    py::class_<Trainer>(m, "Trainer")
        .def_property_readonly("id", &Trainer::id)
        .def_property("gender", &Trainer::gender, &Trainer::setGender)
        .def_property_readonly("bag", [](Trainer& self) -> Bag& { return self.bag(); }, ref)
        .def_property_readonly("money", &Trainer::money)
        .def("add_money", &Trainer::addMoney, py::arg("amount"))
        .def("spend_money", &Trainer::spendMoney, py::arg("amount"))
        .def_property_readonly("party", [](const py::object& self) {
            Trainer& trainer = asTrainer(self);
            std::vector<PokemonRef> out;
            for (std::size_t i = 0; i < trainer.party().size(); ++i)
                out.push_back(PokemonRef::partySlot(trainer, i, self));
            return out;
        })
        .def("party_member", [](const py::object& self, std::size_t index) {
            return PokemonRef::partySlot(asTrainer(self), index, self);
        }, py::arg("index"))
        .def_property_readonly("party_full", &Trainer::partyFull)
        .def("add_to_party", [](Trainer& self, const PokemonRef& pokemon) {
            Pokemon copy = pokemon.get();
            return self.addToParty(std::move(copy));
        }, py::arg("pokemon"))
        .def("remove_from_party", [](const py::object& self, std::size_t index) {
            Trainer& trainer = asTrainer(self);
            if (index >= trainer.party().size()) throw py::index_error("party slot is empty");
            return PokemonRef::owned(trainer.removeFromParty(index), self);
        }, py::arg("index"))
        .def("swap_party", &Trainer::swapParty, py::arg("first"), py::arg("second"))
        .def("first_able_index", &Trainer::firstAbleIndex)
        .def_property_readonly("able_count", &Trainer::ableCount)
        .def_property_readonly("has_able_pokemon", &Trainer::hasAblePokemon)
        .def("heal_all", &Trainer::healAll);

    py::enum_<ReceiveDestination>(m, "ReceiveDestination")
        .value("PARTY", ReceiveDestination::Party)
        .value("PC", ReceiveDestination::Pc)
        .value("NONE", ReceiveDestination::None);

    py::class_<Player, Trainer>(m, "Player")
        .def_property_readonly("name", &Player::name)
        .def_property_readonly("trainer_number", &Player::trainerNumber)
        .def("set_trainer_number", &Player::setTrainerNumber, py::arg("number"))
        .def_property("obedience_level", &Player::obedienceLevel, &Player::setObedienceLevel)
        .def_property_readonly("pc_items", [](Player& self) -> Bag& { return self.pcItems(); }, ref)
        .def_property_readonly("pokedex", [](Player& self) -> Pokedex& { return self.pokedex(); }, ref)
        .def_property_readonly("day_care", [](Player& self) -> DayCare& { return self.dayCare(); }, ref)
        .def_property_readonly("pc", [](Player& self) -> PcStorage& { return self.pc(); }, ref)
        .def("receive_pokemon", [](Player& self, const PokemonRef& pokemon) {
            Pokemon copy = pokemon.get();
            return self.receivePokemon(std::move(copy));
        }, py::arg("pokemon"))
        .def("deposit_to_pc", &Player::depositToPc, py::arg("party_index"))
        .def("withdraw_from_pc", &Player::withdrawFromPc, py::arg("box"), py::arg("slot"))
        .def("add_badge", &Player::addBadge, py::arg("badge_id"))
        .def("has_badge", &Player::hasBadge, py::arg("badge_id"))
        .def_property_readonly("badges", &Player::badges)
        .def_property("location", [](const Player& self) { return self.location(); }, &Player::setLocation)
        .def_property("facing", &Player::facing, &Player::setFacing)
        .def_property_readonly("front", &Player::front)
        .def_property_readonly("visited_maps", &Player::visitedMaps)
        .def("has_visited", &Player::hasVisited, py::arg("map_id"))
        .def("mark_visited", &Player::markVisited, py::arg("map_id"))
        .def_property("repel_steps", &Player::repelSteps, &Player::setRepelSteps)
        .def_property("last_center", [](const Player& self) { return self.lastCenter(); }, &Player::setLastCenter)
        .def_property_readonly("flags", &Player::flags)
        .def("has_flag", &Player::hasFlag, py::arg("flag"))
        .def("set_flag", &Player::setFlag, py::arg("flag"))
        .def("clear_flag", &Player::clearFlag, py::arg("flag"))
        .def_property_readonly("tile_changes", &Player::tileChanges)
        .def("change_tile", &Player::changeTile, py::arg("change"));

    py::class_<Npc, Trainer>(m, "Npc")
        .def_property_readonly("name_key", &Npc::nameKey)
        .def_property_readonly("trainer_class", &Npc::trainerClass)
        .def_property_readonly("reward", &Npc::reward)
        .def_property_readonly("ai_id", &Npc::aiId)
        .def_property_readonly("active_per_side", &Npc::activePerSide)
        .def("dialogue_key", &Npc::dialogueKey, py::arg("line"));

    py::class_<GameState>(m, "GameState")
        .def(py::init([](const Player& player, long long seconds) { return GameState(player, seconds); }),
             py::arg("player"), py::arg("game_seconds") = 0, py::keep_alive<1, 2>())
        .def_property_readonly("player", [](GameState& self) -> Player& { return self.player(); }, ref)
        .def_property_readonly("play_time_seconds", &GameState::playTimeSeconds)
        .def("add_play_time", &GameState::addPlayTime, py::arg("seconds"))
        .def_property("game_seconds", &GameState::gameSeconds, &GameState::setGameSeconds)
        .def_property_readonly("settings", &GameState::settings)
        .def("setting", [](const GameState& self, const std::string& key, std::optional<std::string> fallback) {
            std::optional<std::string> found = self.setting(key);
            return found ? found : fallback;
        }, py::arg("key"), py::arg("fallback") = py::none())
        .def("set_setting", &GameState::setSetting, py::arg("key"), py::arg("value"))
        .def("clear_setting", [](GameState& self, const std::string& key) { self.clearSetting(key); }, py::arg("key"));
}

}

void bindModel(py::module_& m) {
    bindPokemon(m);
    bindContainers(m);
    bindTrainers(m);
}

}
