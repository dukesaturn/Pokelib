#include "logic/menu/PauseMenu.hpp"

#include <algorithm>
#include <array>

namespace game::logic {
namespace {

constexpr int kRootParty = 0;
constexpr int kRootBag = 1;
constexpr int kRootDex = 2;
constexpr int kRootCard = 3;
constexpr int kRootMap = 4;
constexpr int kRootSave = 5;
constexpr int kRootOptions = 6;
constexpr std::array<pokelib::Stat, 6> kStats{pokelib::Stat::Hp,       pokelib::Stat::Attack,
                                              pokelib::Stat::Defense,  pokelib::Stat::SpAttack,
                                              pokelib::Stat::SpDefense, pokelib::Stat::Speed};
constexpr std::array<const char*, 6> kStatKeys{"hp", "attack", "defense", "spAttack", "spDefense", "speed"};

}

PauseMenu::PauseMenu(pokelib::IGameContext& context, pokelib::GameState& state, SoundCues& cues)
    : context_(context), state_(state), cues_(cues) {}

std::string PauseMenu::text(const std::string& key, const pokelib::TextParams& params) const {
    return context_.localization().text(key, params);
}

int PauseMenu::level(const std::string& key) const { return std::stoi(state_.setting(key, "7")); }

void PauseMenu::open() {
    open_ = true;
    moving_.reset();
    cues_.push_back({"open", {}});
    show(Screen::Root, rootCursor_);
}

void PauseMenu::say(std::string message) { view_.message = std::move(message); }

void PauseMenu::show(Screen screen, int cursor) {
    screen_ = screen;
    view_.cursor = cursor;
    view_.message.clear();
    build();
}

void PauseMenu::build() {
    const int cursor = view_.cursor;
    view_.entries.clear();
    view_.facts.clear();
    view_.portrait.clear();
    view_.dex.reset();
    view_.help = text("ui.menu_help");
    switch (screen_) {
    case Screen::Root:
        view_.title = text("ui.menu");
        for (const auto* key : {"ui.menu_party", "ui.menu_bag", "ui.menu_dex", "ui.menu_card", "ui.menu_map",
                                "ui.menu_save", "ui.menu_options", "ui.menu_close"})
            view_.entries.push_back({text(key), {}, {}, -1.0F, false});
        break;
    case Screen::Party:
    case Screen::ItemTarget: buildParty(); break;
    case Screen::Bag: buildBag(); break;
    case Screen::Dex: buildDex(); break;
    case Screen::Card: buildCard(); break;
    case Screen::Options: buildOptions(); break;
    case Screen::Member: buildMember(); break;
    }
    const int count = static_cast<int>(view_.entries.size());
    view_.cursor = count == 0 ? 0 : std::clamp(cursor, 0, count - 1);
    if (screen_ == Screen::Party || screen_ == Screen::ItemTarget) {
        const auto& party = state_.player().party();
        if (!party.empty()) describe(party[static_cast<std::size_t>(view_.cursor)]);
    }
    if (screen_ == Screen::Dex && !view_.entries.empty()) describeEntry();
}

void PauseMenu::describeEntry() {
    const auto& pokedex = state_.player().pokedex();
    const auto entry = pokedex.entries()[static_cast<std::size_t>(view_.cursor)];
    DexView dex;
    dex.known = entry.status != pokelib::DexStatus::Unseen;
    dex.number = std::to_string(entry.dexNumber);
    dex.number.insert(0, dex.number.size() < 3 ? 3 - dex.number.size() : 0, '0');
    dex.name = dex.known ? text("species." + entry.speciesId) : "???";
    dex.description = "...";
    dex.seen = text("ui.dex_seen") + " " + std::to_string(pokedex.seenCount());
    dex.caught = text("ui.dex_caught") + " " + std::to_string(pokedex.caughtCount());
    if (dex.known) {
        view_.portrait = entry.speciesId;
        const auto& species = context_.data().species(entry.speciesId);
        const auto decimal = [this](int tenths) {
            const char* point = context_.localization().language() == "it" ? "," : ".";
            return std::to_string(tenths / 10) + point + std::to_string(tenths % 10);
        };
        std::string abilities;
        for (const auto& ability : species.abilities)
            abilities += (abilities.empty() ? "" : ", ") + text("ability." + ability);
        std::string groups;
        for (const auto& group : species.eggGroups)
            groups += (groups.empty() ? "" : ", ") + text("egg_group." + group);
        std::string gender = "-";
        if (species.malePercent) {
            const int male = static_cast<int>(*species.malePercent * 10.0 + 0.5);
            gender = "M " + decimal(male) + "%   F " + decimal(1000 - male) + "%";
        }
        dex.measures = {{text("ui.height"), decimal(species.heightDm) + " m"},
                        {text("ui.weight"), decimal(species.weightHg) + " kg"},
                        {text("ui.catch_rate"), std::to_string(species.catchRate)},
                        {text("ui.gender_ratio"), gender},
                        {text("ui.abilities"), abilities.empty() ? "-" : abilities},
                        {text("ui.egg_groups"), groups.empty() ? "-" : groups}};
        for (const auto type : species.types) {
            const auto& id = context_.data().types().id(type);
            dex.types.emplace_back(id, text("type." + id));
        }
        const std::string key = "species_description." + entry.speciesId;
        if (context_.localization().has(key)) dex.description = text(key);
    }
    view_.dex = std::move(dex);
}

void PauseMenu::buildParty() {
    view_.title = screen_ == Screen::ItemTarget ? text("ui.choose_on") : text("ui.menu_party");
    view_.help = text(screen_ == Screen::ItemTarget ? "ui.menu_help" : "ui.party_help");
    const auto& party = state_.player().party();
    for (std::size_t i = 0; i < party.size(); ++i) {
        const auto& member = party[i];
        const std::string name =
            member.nickname().empty() ? text("species." + member.baseSpecies().id) : member.nickname();
        view_.entries.push_back(
            {name,
             text("ui.level") + " " + std::to_string(member.level()) + "   " + text("ui.hp") + " " +
                 std::to_string(member.hp()) + "/" + std::to_string(member.maxHp()),
             context_.data().types().id(member.species().types.front()),
             static_cast<float>(member.hp()) / static_cast<float>(std::max(1, member.maxHp())), moving_ == i});
    }
}

void PauseMenu::describe(const pokelib::Pokemon& pokemon) {
    view_.portrait = pokemon.baseSpecies().id;
    std::string types;
    for (const auto type : pokemon.species().types)
        types += (types.empty() ? "" : " / ") + text("type." + context_.data().types().id(type));
    view_.facts.emplace_back(text("ui.types"), types);
    view_.facts.emplace_back(text("ui.nature"), text("nature." + pokemon.nature().id));
    view_.facts.emplace_back(text("ui.ability"), text("ability." + pokemon.abilityId()));
    view_.facts.emplace_back(text("ui.status"), pokemon.status() == pokelib::Status::None
                                                    ? "-"
                                                    : text("status." + std::string(pokelib::statusId(pokemon.status()))));
    view_.facts.emplace_back(text("ui.held"),
                             pokemon.heldItemId().empty() ? "-" : text("item." + pokemon.heldItemId()));
    view_.facts.emplace_back(text("ui.experience"), std::to_string(pokemon.experience()));
    view_.facts.emplace_back(text("ui.next_level"), std::to_string(pokemon.experienceForNextLevel()));
    for (std::size_t i = 0; i < kStats.size(); ++i)
        view_.facts.emplace_back(text("stat." + std::string(kStatKeys[i])), std::to_string(pokemon.stat(kStats[i])));
    for (const auto& move : pokemon.moves())
        view_.facts.emplace_back(text("move." + move.moveId),
                                 text("ui.pp") + " " + std::to_string(move.pp) + "/" + std::to_string(move.maxPp));
}

std::vector<pokelib::ItemCategory> PauseMenu::pockets() const {
    std::vector<pokelib::ItemCategory> result;
    for (int i = 0; i <= static_cast<int>(pokelib::ItemCategory::Misc); ++i) {
        const auto category = static_cast<pokelib::ItemCategory>(i);
        if (!state_.player().bag().pocket(category).empty()) result.push_back(category);
    }
    return result;
}

void PauseMenu::buildBag() {
    view_.title = text("ui.menu_bag");
    view_.help = text("ui.bag_help");
    const auto available = pockets();
    if (available.empty()) {
        view_.message = text("ui.no_entries");
        return;
    }
    pocket_ %= available.size();
    const auto category = available[pocket_];
    view_.title += "  -  " + text("category." + std::string(pokelib::itemCategoryId(category)));
    for (const auto& entry : state_.player().bag().pocket(category))
        view_.entries.push_back({text("item." + entry.itemId), "x" + std::to_string(entry.quantity), {}, -1.0F, false});
}

void PauseMenu::buildDex() {
    view_.title = text("ui.menu_dex");
    view_.help = text("ui.dex_help");
    for (const auto& entry : state_.player().pokedex().entries()) {
        std::string number = std::to_string(entry.dexNumber);
        number.insert(0, number.size() < 3 ? 3 - number.size() : 0, '0');
        const bool known = entry.status != pokelib::DexStatus::Unseen;
        view_.entries.push_back({number + "  " + (known ? text("species." + entry.speciesId) : "???"),
                                 entry.status == pokelib::DexStatus::Caught ? text("ui.dex_caught") : "", {}, -1.0F,
                                 false});
    }
}

void PauseMenu::buildCard() {
    const auto& player = state_.player();
    const long long seconds = state_.playTimeSeconds();
    view_.title = text("ui.menu_card");
    std::string minutes = std::to_string(seconds / 60 % 60);
    minutes.insert(0, minutes.size() < 2 ? 1 : 0, '0');
    view_.facts = {{text("ui.name"), player.name()},
                   {text("ui.money"), std::to_string(player.money())},
                   {text("ui.badges"), std::to_string(player.badges().size())},
                   {text("ui.play_time"), std::to_string(seconds / 3600) + ":" + minutes},
                   {text("ui.dex_seen"), std::to_string(player.pokedex().seenCount())},
                   {text("ui.dex_caught"), std::to_string(player.pokedex().caughtCount())},
                   {text("ui.place"), text("map." + player.location().mapId)}};
}

void PauseMenu::buildOptions() {
    view_.title = text("ui.menu_options");
    view_.help = text("ui.options_help");
    view_.entries = {{text("ui.music_volume"), std::to_string(level("musicVolume")) + " / 10", {}, -1.0F, false},
                     {text("ui.sound_volume"), std::to_string(level("soundVolume")) + " / 10", {}, -1.0F, false}};
}

void PauseMenu::buildMember() {
    const auto& member = state_.player().party()[member_];
    view_.title = member.nickname().empty() ? text("species." + member.baseSpecies().id) : member.nickname();
    for (const auto* key : {"ui.menu_fly", "ui.menu_move"}) view_.entries.push_back({text(key), {}, {}, -1.0F, false});
    describe(member);
}

PauseAction PauseMenu::update(Command command) {
    const int count = static_cast<int>(view_.entries.size());
    if (command == Command::Menu) {
        moving_.reset();
        open_ = false;
        cues_.push_back({"back", {}});
    } else if (command == Command::Back) {
        back();
    } else if ((command == Command::Up || command == Command::Down) && count > 0) {
        view_.cursor = (view_.cursor + (command == Command::Up ? count - 1 : 1)) % count;
        view_.message.clear();
        cues_.push_back({"cursor", {}});
        build();
    } else if (command == Command::Left || command == Command::Right) {
        side(command == Command::Left ? -1 : 1);
    } else if (command == Command::Confirm) {
        return confirm();
    }
    return PauseAction::None;
}

void PauseMenu::side(int step) {
    if (screen_ == Screen::Bag && !pockets().empty()) {
        const auto size = pockets().size();
        pocket_ = (pocket_ + size + static_cast<std::size_t>(step + static_cast<int>(size))) % size;
        cues_.push_back({"cursor", {}});
        show(Screen::Bag, 0);
    } else if (screen_ == Screen::Dex) {
        view_.cursor += step * 10;
        cues_.push_back({"cursor", {}});
        build();
    } else if (screen_ == Screen::Options) {
        const std::string key = view_.cursor == 0 ? "musicVolume" : "soundVolume";
        state_.setSetting(key, std::to_string(std::clamp(level(key) + step, 0, 10)));
        cues_.push_back({"select", {}});
        build();
    }
}

PauseAction PauseMenu::confirm() {
    if (view_.entries.empty() && screen_ != Screen::Card) return PauseAction::None;
    const auto cursor = static_cast<std::size_t>(view_.cursor);
    cues_.push_back({"select", {}});
    switch (screen_) {
    case Screen::Root:
        rootCursor_ = view_.cursor;
        if (view_.cursor == kRootParty) show(Screen::Party, 0);
        else if (view_.cursor == kRootBag) show(Screen::Bag, 0);
        else if (view_.cursor == kRootDex) show(Screen::Dex, 0);
        else if (view_.cursor == kRootCard) show(Screen::Card, 0);
        else if (view_.cursor == kRootOptions) show(Screen::Options, 0);
        else if (view_.cursor == kRootMap) return PauseAction::Map;
        else if (view_.cursor == kRootSave) return PauseAction::Save;
        else open_ = false;
        break;
    case Screen::Party: {
        cues_.push_back({"cry", state_.player().party()[cursor].baseSpecies().id});
        if (!moving_ && state_.player().party()[cursor].knowsMove("fly")) {
            member_ = cursor;
            show(Screen::Member, 0);
            break;
        }
        if (!moving_) {
            moving_ = cursor;
        } else {
            if (*moving_ != cursor) state_.player().swapParty(*moving_, cursor);
            moving_.reset();
        }
        build();
        break;
    }
    case Screen::Bag: {
        const auto entry = state_.player().bag().pocket(pockets()[pocket_])[cursor];
        const auto item = context_.data().findItem(entry.itemId);
        if (!item || item->get().effects.empty() || item->get().category == pokelib::ItemCategory::Ball) {
            view_.message = text("ui.cannot_use");
            break;
        }
        item_ = entry.itemId;
        bagCursor_ = view_.cursor;
        show(Screen::ItemTarget, 0);
        break;
    }
    case Screen::ItemTarget: {
        const auto& member = state_.player().party()[cursor];
        const std::string from = member.baseSpecies().id;
        const std::string name = member.nickname().empty() ? text("species." + from) : member.nickname();
        const auto result = context_.itemService().useOnParty(state_.player(), item_, cursor);
        std::string message;
        for (const auto& line : result.messages) message += (message.empty() ? "" : " ") + line;
        if (message.empty() && !result.used) message = text("ui.no_effect");
        if (result.used) cues_.push_back({"heal", {}});
        show(Screen::Bag, bagCursor_);
        view_.message = message.empty() ? text("ui.item_used", {{"item", text("item." + item_)}}) : message;
        if (result.evolvedInto) {
            evolved_ = {from, *result.evolvedInto, name, cursor, false};
            return PauseAction::Evolve;
        }
        if (result.levelUp && result.levelUp->levelsGained > 0) {
            if (const auto target = context_.evolutions().pending(state_.player(), cursor)) {
                evolved_ = {from, *target, name, cursor, true};
                return PauseAction::Evolve;
            }
        }
        break;
    }
    case Screen::Dex: {
        const auto entry = state_.player().pokedex().entries()[cursor];
        if (entry.status != pokelib::DexStatus::Unseen) cues_.push_back({"cry", entry.speciesId});
        break;
    }
    case Screen::Member:
        if (view_.cursor == 1) {
            show(Screen::Party, static_cast<int>(member_));
            moving_ = member_;
            build();
        } else if (context_.world().canFly(state_.player())) {
            return PauseAction::Fly;
        } else {
            view_.message = text("ui.cannot_fly");
        }
        break;
    case Screen::Card:
    case Screen::Options: break;
    }
    return PauseAction::None;
}

void PauseMenu::back() {
    cues_.push_back({"back", {}});
    if (moving_) {
        moving_.reset();
        build();
        return;
    }
    if (screen_ == Screen::Root) open_ = false;
    else if (screen_ == Screen::ItemTarget) show(Screen::Bag, bagCursor_);
    else if (screen_ == Screen::Member) show(Screen::Party, static_cast<int>(member_));
    else show(Screen::Root, rootCursor_);
}

}
