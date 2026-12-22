#include <algorithm>
#include <exception>

#include "Components.hpp"
#include "pokelib/core/CoreServices.hpp"

namespace pokelib {
namespace impl {
namespace {

using core::IJsonNode;
using core::JsonValue;

std::string dexStatusId(DexStatus status) { return status == DexStatus::Caught ? "caught" : "seen"; }

JsonValue statsToJson(const StatArray<int>& values) {
    JsonValue out = JsonValue::object();
    for (std::size_t i = 0; i < kStatCount; ++i)
        out.set(statId(static_cast<Stat>(i)), JsonValue::integer(values[i]));
    return out;
}

JsonValue pendingToJson(const std::vector<std::string>& moves) {
    JsonValue out = JsonValue::array();
    for (const auto& move : moves) out.push(JsonValue::string(move));
    return out;
}

JsonValue pokemonToJson(const Pokemon& pokemon) {
    const PokemonState state = pokemon.snapshot();
    JsonValue moves = JsonValue::array();
    for (const auto& slot : state.moves)
        moves.push(JsonValue::object()
                       .set("move", JsonValue::string(slot.moveId))
                       .set("pp", JsonValue::integer(slot.pp))
                       .set("maxPp", JsonValue::integer(slot.maxPp))
                       .set("ppUps", JsonValue::integer(slot.ppUps)));
    return JsonValue::object()
        .set("species", JsonValue::string(state.speciesId))
        .set("nickname", JsonValue::string(state.nickname))
        .set("level", JsonValue::integer(state.level))
        .set("experience", JsonValue::integer(state.experience.value_or(0)))
        .set("nature", JsonValue::string(state.natureId))
        .set("ivs", statsToJson(state.ivs))
        .set("evs", statsToJson(state.evs))
        .set("hp", JsonValue::integer(state.hp.value_or(0)))
        .set("status", JsonValue::string(statusId(state.status)))
        .set("statusCounter", JsonValue::integer(state.statusCounter))
        .set("moves", std::move(moves))
        .set("heldItem", JsonValue::string(state.heldItemId))
        .set("gender", JsonValue::string(std::string(genderId(*state.gender))))
        .set("ability", JsonValue::string(state.abilityId))
        .set("friendship", JsonValue::integer(state.friendship))
        .set("owner", JsonValue::string(state.ownerId))
        .set("originalTrainer", JsonValue::string(state.originalTrainerId))
        .set("originalTrainerName", JsonValue::string(state.originalTrainerName))
        .set("originalTrainerNumber", JsonValue::string(state.originalTrainerNumber))
        .set("shiny", JsonValue::boolean(state.shiny))
        .set("eggSteps", JsonValue::integer(state.eggSteps))
        .set("pendingMoves", pendingToJson(state.pendingMoves));
}

StatArray<int> statsFromJson(const IJsonNode& node) {
    StatArray<int> out{};
    for (std::size_t i = 0; i < kStatCount; ++i)
        out[i] = static_cast<int>(node.getInt(statId(static_cast<Stat>(i))));
    return out;
}

PokemonState pokemonFromJson(const IJsonNode& node, int version, const BattleConfig& battle) {
    PokemonState state;
    state.speciesId = node.getString("species");
    state.nickname = node.getString("nickname");
    state.level = static_cast<int>(node.getInt("level"));
    state.experience = static_cast<int>(node.getInt("experience"));
    state.natureId = node.getString("nature");
    state.ivs = statsFromJson(*node.at("ivs"));
    state.evs = statsFromJson(*node.at("evs"));
    state.hp = static_cast<int>(node.getInt("hp"));
    const std::string status = node.getString("status");
    const auto parsed = battle.findStatus(status);
    if (!parsed) throw SaveError("unknown status '" + status + "' at " + node.at("status")->path());
    state.status = *parsed;
    state.statusCounter = static_cast<int>(node.getInt("statusCounter"));
    for (const auto& slot : node.at("moves")->elements())
        state.moves.push_back(MoveSlot{slot->getString("move"), static_cast<int>(slot->getInt("pp")),
                                       static_cast<int>(slot->getInt("maxPp")),
                                       static_cast<int>(slot->getIntOr("ppUps", 0))});
    state.heldItemId = node.getString("heldItem");
    if (version >= 2) {
        const std::string gender = node.getString("gender");
        state.gender = genderFromId(gender);
        if (!state.gender) throw SaveError("unknown gender '" + gender + "' at " + node.at("gender")->path());
        state.abilityId = node.getString("ability");
    }
    state.friendship = static_cast<int>(node.getInt("friendship"));
    state.ownerId = node.getString("owner");
    state.originalTrainerId = node.getString("originalTrainer");
    state.originalTrainerName = node.getStringOr("originalTrainerName", state.originalTrainerId);
    state.originalTrainerNumber = node.getStringOr("originalTrainerNumber", "");
    state.shiny = node.getBoolOr("shiny", false);
    state.eggSteps = static_cast<int>(node.getIntOr("eggSteps", 0));
    if (node.contains("pendingMoves"))
        for (const auto& move : node.at("pendingMoves")->elements()) state.pendingMoves.push_back(move->asString());
    return state;
}

class SaveService final : public ISaveService {
public:
    SaveService(const core::IJsonService& json, const IDataRepository& data,
                const IPokemonFactory& pokemonFactory, const ITrainerFactory& trainerFactory,
                IEventService& events)
        : json_(json), data_(data), pokemonFactory_(pokemonFactory), trainerFactory_(trainerFactory), events_(events) {}

    std::string serialize(const Player& player) const override {
        return json_.get().serialize(toValue(player), true);
    }

    Player deserialize(std::string_view text) const override {
        return guarded([&] { return std::move(readState(*json_.get().parse(text)).player()); });
    }

    std::string serialize(const GameState& state) const override {
        return json_.get().serialize(toValue(state.player(), std::cref(state)), true);
    }

    GameState deserializeState(std::string_view text) const override {
        GameState state = guarded([&] { return readState(*json_.get().parse(text)); });
        events_.run(state.player(), "game_loaded");
        return state;
    }

    void save(const GameState& state, const std::filesystem::path& file) const override {
        writeFile(toValue(state.player(), std::cref(state)), file);
    }

    void saveGame(GameState& state, const std::filesystem::path& file) const override {
        events_.run(state.player(), "game_saved", state.player().location().mapId);
        save(state, file);
    }

    GameState loadState(const std::filesystem::path& file) const override {
        GameState state = guarded([&] { return readState(*json_.get().parseFile(file)); });
        events_.run(state.player(), "game_loaded");
        return state;
    }

    SaveSummary describe(const std::filesystem::path& file) const override {
        return guarded([&] {
            const auto root = json_.get().parseFile(file);
            SaveSummary out;
            out.version = static_cast<int>(root->getInt("version"));
            if (out.version < 1 || out.version > kSaveFormatVersion)
                throw SaveError("unsupported save format version " + std::to_string(out.version));
            const auto player = root->at("player");
            out.playerName = player->getString("name");
            out.money = static_cast<int>(player->getInt("money"));
            out.badges = static_cast<int>(player->at("badges")->elements().size());
            if (player->contains("location")) out.mapId = player->at("location")->getString("map");
            out.partySize = static_cast<int>(root->at("party")->elements().size());
            for (const auto& entry : root->at("pokedex")->elements())
                if (entry->getString("status") == "caught") ++out.pokedexCaught;
            if (root->contains("game")) out.playTimeSeconds = root->at("game")->getInt("playTime");
            return out;
        });
    }

    void save(const Player& player, const std::filesystem::path& file) const override {
        writeFile(toValue(player), file);
    }

    Player load(const std::filesystem::path& file) const override {
        return guarded([&] { return std::move(readState(*json_.get().parseFile(file)).player()); });
    }

private:
    void writeFile(const JsonValue& value, const std::filesystem::path& file) const {
        try {
            json_.get().writeFile(file, value);
        } catch (const std::exception& e) {
            throw SaveError(std::string("cannot save: ") + e.what());
        }
    }

    template <typename Fn>
    static auto guarded(Fn&& fn) -> decltype(fn()) {
        try {
            return fn();
        } catch (const SaveError&) {
            throw;
        } catch (const std::exception& e) {
            throw SaveError(std::string("invalid save: ") + e.what());
        }
    }

    static JsonValue locationToJson(const Location& location) {
        return JsonValue::object()
            .set("map", JsonValue::string(location.mapId))
            .set("x", JsonValue::integer(location.position.x))
            .set("y", JsonValue::integer(location.position.y))
            .set("building", JsonValue::string(location.buildingId))
            .set("returnMap", JsonValue::string(location.returnMapId))
            .set("returnX", JsonValue::integer(location.returnPosition.x))
            .set("returnY", JsonValue::integer(location.returnPosition.y));
    }

    JsonValue toValue(const Player& player, OptionalRef<const GameState> state = std::nullopt) const {
        JsonValue playerNode = JsonValue::object();
        playerNode.set("id", JsonValue::string(player.id()))
            .set("name", JsonValue::string(player.name()))
            .set("trainerNumber", JsonValue::string(player.trainerNumber()))
            .set("money", JsonValue::integer(player.money()))
            .set("gender", JsonValue::string(std::string(genderId(player.gender()))));
        JsonValue badges = JsonValue::array();
        for (const auto& badge : player.badges()) badges.push(JsonValue::string(badge));
        playerNode.set("badges", std::move(badges));
        if (player.obedienceLevel() != data_.get().gameConfig().baseObedienceLevel)
            playerNode.set("obedience", JsonValue::integer(player.obedienceLevel()));
        playerNode.set("location", locationToJson(player.location()));
        playerNode.set("facing", JsonValue::string(std::string(directionId(player.facing()))));
        if (player.lastCenter()) playerNode.set("lastCenter", locationToJson(*player.lastCenter()));
        {
            JsonValue visited = JsonValue::array();
            for (const auto& mapId : player.visitedMaps()) visited.push(JsonValue::string(mapId));
            playerNode.set("visited", std::move(visited));
        }
        if (player.repelSteps() > 0) playerNode.set("repelSteps", JsonValue::integer(player.repelSteps()));
        JsonValue changes = JsonValue::array();
        for (const auto& change : player.tileChanges())
            changes.push(JsonValue::object()
                             .set("map", JsonValue::string(change.mapId))
                             .set("x", JsonValue::integer(change.position.x))
                             .set("y", JsonValue::integer(change.position.y))
                             .set("tile", JsonValue::string(change.tileId)));
        playerNode.set("tileChanges", std::move(changes));
        JsonValue flags = JsonValue::array();
        for (const auto& flag : player.flags()) flags.push(JsonValue::string(flag));
        playerNode.set("flags", std::move(flags));

        JsonValue party = JsonValue::array();
        for (const auto& pokemon : player.party()) party.push(pokemonToJson(pokemon));

        std::optional<JsonValue> dayCareNode;
        JsonValue pc = JsonValue::array();
        for (std::size_t box = 0; box < player.pc().boxCount(); ++box)
            for (std::size_t slot = 0; slot < player.pc().boxSize(); ++slot)
                if (auto pokemon = player.pc().at(box, slot))
                    pc.push(JsonValue::object()
                                .set("box", JsonValue::integer(static_cast<std::int64_t>(box)))
                                .set("slot", JsonValue::integer(static_cast<std::int64_t>(slot)))
                                .set("pokemon", pokemonToJson(pokemon->get())));

        if (!player.dayCare().empty() || player.dayCare().hasEgg()) {
            JsonValue care = JsonValue::object();
            JsonValue inside = JsonValue::array();
            for (const auto& pokemon : player.dayCare().pokemon()) inside.push(pokemonToJson(pokemon));
            care.set("pokemon", std::move(inside)).set("steps", JsonValue::integer(player.dayCare().steps()));
            if (player.dayCare().hasEgg()) care.set("egg", pokemonToJson(*player.dayCare().egg()));
            dayCareNode = std::move(care);
        }

        JsonValue bag = JsonValue::array();
        for (const auto& entry : player.bag().entries())
            bag.push(JsonValue::object()
                         .set("item", JsonValue::string(entry.itemId))
                         .set("quantity", JsonValue::integer(entry.quantity)));

        JsonValue pcItems = JsonValue::array();
        for (const auto& entry : player.pcItems().entries())
            pcItems.push(JsonValue::object()
                             .set("item", JsonValue::string(entry.itemId))
                             .set("quantity", JsonValue::integer(entry.quantity)));

        JsonValue dex = JsonValue::array();
        for (const auto& entry : player.pokedex().entries())
            if (entry.status != DexStatus::Unseen)
                dex.push(JsonValue::object()
                             .set("species", JsonValue::string(entry.speciesId))
                             .set("status", JsonValue::string(dexStatusId(entry.status))));

        JsonValue out = JsonValue::object();
        out.set("version", JsonValue::integer(kSaveFormatVersion))
            .set("player", std::move(playerNode))
            .set("party", std::move(party))
            .set("pc", std::move(pc))
            .set("bag", std::move(bag))
            .set("pokedex", std::move(dex));
        if (dayCareNode) out.set("dayCare", std::move(*dayCareNode));
        if (!player.pcItems().entries().empty()) out.set("pcItems", std::move(pcItems));
        if (state) {
            JsonValue settings = JsonValue::object();
            for (const auto& [key, value] : state->get().settings()) settings.set(key, JsonValue::string(value));
            out.set("game", JsonValue::object()
                                .set("playTime", JsonValue::integer(state->get().playTimeSeconds()))
                                .set("gameSeconds", JsonValue::integer(state->get().gameSeconds()))
                                .set("settings", std::move(settings)));
        }
        return out;
    }

    GameState readState(const IJsonNode& root) const {
        const auto version = root.getInt("version");
        if (version < 1 || version > kSaveFormatVersion)
            throw SaveError("unsupported save version " + std::to_string(version) + " (supported: 1 to " +
                            std::to_string(kSaveFormatVersion) + ")");
        GameState state(readPlayer(root, static_cast<int>(version)),
                        data_.get().worldConfig().clock.startHour * 3600LL);
        if (version >= 5 && root.contains("game")) {
            const auto game = root.at("game");
            const auto playTime = game->getInt("playTime");
            const auto gameSeconds = game->getInt("gameSeconds");
            if (playTime < 0) throw SaveError("negative play time at " + game->at("playTime")->path());
            if (gameSeconds < 0) throw SaveError("negative game time at " + game->at("gameSeconds")->path());
            state.addPlayTime(playTime);
            state.setGameSeconds(gameSeconds);
            for (const auto& [key, node] : game->at("settings")->members()) {
                if (key.empty()) throw SaveError("empty setting key at " + node->path());
                state.setSetting(key, node->asString());
            }
        }
        return state;
    }

    Location readLocation(const IJsonNode& locationNode) const {
        const IDataRepository& data = data_.get();
        Location location{locationNode.getString("map"),
                          {static_cast<int>(locationNode.getInt("x")), static_cast<int>(locationNode.getInt("y"))},
                          locationNode.getString("building"),
                          locationNode.getString("returnMap"),
                          {static_cast<int>(locationNode.getInt("returnX")), static_cast<int>(locationNode.getInt("returnY"))}};
        const auto map = data.findMap(location.mapId);
        if (!map) throw SaveError("unknown map '" + location.mapId + "' at " + locationNode.path());
        if (!map->get().inBounds(location.position))
            throw SaveError("position outside map '" + location.mapId + "' at " + locationNode.path());
        if (location.inBuilding()) {
            const auto building = data.findBuilding(location.buildingId);
            if (!building) throw SaveError("unknown building '" + location.buildingId + "' at " + locationNode.path());
            Position door = location.position;
            std::reference_wrapper<const MapData> doorMap = map->get();
            if (building->get().hasInterior()) {
                if (location.mapId != building->get().interiorMap)
                    throw SaveError("building '" + location.buildingId + "' has its interior on another map at " +
                                    locationNode.path());
                const auto outside = data.findMap(location.returnMapId);
                if (!outside) throw SaveError("unknown return map '" + location.returnMapId + "' at " + locationNode.path());
                door = location.returnPosition;
                doorMap = outside->get();
            }
            const auto placement = doorMap.get().buildingWithDoorAt(door);
            if (!placement || placement->get().buildingId != location.buildingId)
                throw SaveError("building '" + location.buildingId + "' has no door at the saved position at " +
                                locationNode.path());
        } else if (!location.returnMapId.empty()) {
            throw SaveError("a return map is saved outside a building at " + locationNode.path());
        }
        return location;
    }

    void readWorldState(const IJsonNode& playerNode, Player& player, int version) const {
        const IDataRepository& data = data_.get();
        player.setLocation(readLocation(*playerNode.at("location")));

        if (version >= 5) {
            const std::string facing = playerNode.getString("facing");
            const auto parsed = directionFromId(facing);
            if (!parsed) throw SaveError("unknown facing '" + facing + "' at " + playerNode.at("facing")->path());
            player.setFacing(*parsed);
            if (playerNode.contains("visited"))
                for (const auto& node : playerNode.at("visited")->elements()) {
                    if (!data.findMap(node->asString()))
                        throw SaveError("unknown visited map '" + node->asString() + "' at " + node->path());
                    player.markVisited(node->asString());
                }
            if (playerNode.contains("repelSteps")) {
                const auto steps = playerNode.getInt("repelSteps");
                if (steps < 0) throw SaveError("negative repel steps at " + playerNode.at("repelSteps")->path());
                player.setRepelSteps(static_cast<int>(steps));
            }
            if (playerNode.contains("lastCenter")) {
                Location center = readLocation(*playerNode.at("lastCenter"));
                const auto building = data.findBuilding(center.buildingId);
                if (!building || !building->get().hasService(BuildingService::Heal))
                    throw SaveError("the last center is not a healing building at " +
                                    playerNode.at("lastCenter")->path());
                player.setLastCenter(std::move(center));
            }
        }

        if (version >= 4)
            for (const auto& node : playerNode.at("flags")->elements()) {
                if (!data.isKnownFlag(node->asString()))
                    throw SaveError("unknown flag '" + node->asString() + "' at " + node->path());
                player.setFlag(node->asString());
            }

        for (const auto& node : playerNode.at("tileChanges")->elements()) {
            TileChange change{node->getString("map"),
                              {static_cast<int>(node->getInt("x")), static_cast<int>(node->getInt("y"))},
                              node->getString("tile")};
            const auto changedMap = data.findMap(change.mapId);
            if (!changedMap || !changedMap->get().inBounds(change.position))
                throw SaveError("tile change outside the world at " + node->path());
            const auto original = data.worldConfig().findTile(changedMap->get().tileIdAt(change.position));
            if (original->get().kind != TileKind::Breakable || original->get().becomes != change.tileId)
                throw SaveError("invalid tile change at " + node->path());
            player.changeTile(std::move(change));
        }
    }

    Player readPlayer(const IJsonNode& root, int version) const {
        const auto playerNode = root.at("player");
        Player player = trainerFactory_.get().createPlayer(playerNode->getString("id"),
                                                           playerNode->getString("name"));
        if (playerNode->contains("trainerNumber") && !player.setTrainerNumber(playerNode->getString("trainerNumber")))
            throw SaveError("invalid trainer number at " + playerNode->at("trainerNumber")->path());

        if (playerNode->contains("gender")) {
            const std::string gender = playerNode->getString("gender");
            const auto parsed = genderFromId(gender);
            if (!parsed || *parsed == Gender::Genderless) throw SaveError("unknown gender '" + gender + "' at " + playerNode->at("gender")->path());
            player.setGender(*parsed);
        }

        const auto money = playerNode->getInt("money");
        if (money < 0) throw SaveError("negative money at " + playerNode->at("money")->path());
        player.addMoney(static_cast<int>(money));
        for (const auto& badge : playerNode->at("badges")->elements()) player.addBadge(badge->asString());

        if (playerNode->contains("obedience")) {
            const auto level = playerNode->getInt("obedience");
            if (level < 1 || level > data_.get().gameConfig().maxLevel)
                throw SaveError("invalid obedience level at " + playerNode->at("obedience")->path());
            player.setObedienceLevel(static_cast<int>(level));
        }

        if (version >= 3) readWorldState(*playerNode, player, version);

        for (const auto& node : root.at("party")->elements()) {
            if (!player.addToParty(pokemonFactory_.get().restore(pokemonFromJson(*node, version, data_.get().battleConfig()))))
                throw SaveError("party is larger than allowed at " + node->path());
        }

        for (const auto& node : root.at("pc")->elements()) {
            const auto box = node->getInt("box");
            const auto slot = node->getInt("slot");
            if (box < 0 || slot < 0 || static_cast<std::size_t>(box) >= player.pc().boxCount() ||
                static_cast<std::size_t>(slot) >= player.pc().boxSize())
                throw SaveError("PC location out of range at " + node->path());
            Pokemon pokemon = pokemonFactory_.get().restore(pokemonFromJson(*node->at("pokemon"), version, data_.get().battleConfig()));
            if (!player.pc().depositAt(std::move(pokemon), static_cast<std::size_t>(box),
                                       static_cast<std::size_t>(slot)))
                throw SaveError("PC slot used twice at " + node->path());
        }

        if (root.contains("dayCare")) {
            const auto care = root.at("dayCare");
            for (const auto& node : care->at("pokemon")->elements()) {
                if (player.dayCare().full()) throw SaveError("the day care has too many Pokémon at " + node->path());
                player.dayCare().add(pokemonFactory_.get().restore(pokemonFromJson(*node, version, data_.get().battleConfig())));
            }
            const auto steps = care->getInt("steps");
            if (steps < 0) throw SaveError("negative day care steps at " + care->path());
            player.dayCare().setSteps(static_cast<int>(steps));
            if (care->contains("egg")) {
                Pokemon egg = pokemonFactory_.get().restore(pokemonFromJson(*care->at("egg"), version, data_.get().battleConfig()));
                if (!egg.isEgg()) throw SaveError("the day care egg is not an egg at " + care->at("egg")->path());
                player.dayCare().setEgg(std::move(egg));
            }
        }

        for (const auto& node : root.at("bag")->elements()) {
            const auto quantity = node->getInt("quantity");
            if (quantity < 1 || player.bag().add(node->getString("item"), static_cast<int>(quantity)) !=
                                    static_cast<int>(quantity))
                throw SaveError("invalid item quantity at " + node->path());
        }

        if (root.contains("pcItems"))
            for (const auto& node : root.at("pcItems")->elements()) {
                const auto quantity = node->getInt("quantity");
                if (quantity < 1 || player.pcItems().add(node->getString("item"), static_cast<int>(quantity)) !=
                                        static_cast<int>(quantity))
                    throw SaveError("invalid stored item quantity at " + node->path());
            }

        for (const auto& node : root.at("pokedex")->elements()) {
            const std::string status = node->getString("status");
            if (status == "caught") player.pokedex().markCaught(node->getString("species"));
            else if (status == "seen") player.pokedex().markSeen(node->getString("species"));
            else throw SaveError("unknown pokedex status '" + status + "' at " + node->path());
        }
        return player;
    }

    std::reference_wrapper<const core::IJsonService> json_;
    std::reference_wrapper<const IDataRepository> data_;
    std::reference_wrapper<const IPokemonFactory> pokemonFactory_;
    std::reference_wrapper<const ITrainerFactory> trainerFactory_;
    IEventService& events_;
};

}
}

std::unique_ptr<ISaveService> createSaveService(const core::IJsonService& json,
                                                const IDataRepository& data,
                                                const IPokemonFactory& pokemonFactory,
                                                const ITrainerFactory& trainerFactory,
                                                IEventService& events) {
    return std::make_unique<impl::SaveService>(json, data, pokemonFactory, trainerFactory, events);
}

}
