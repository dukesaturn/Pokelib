#include "logic/app/Game.hpp"

#include "logic/world/BattleEvents.hpp"

namespace game::logic {
namespace {

std::unique_ptr<pokelib::IGameContext> makeContext(const std::filesystem::path& data, const std::string& language) {
    pokelib::GameOptions options;
    options.dataOverrideDirectory = data;
    options.language = language;
    auto context = pokelib::createGameContext(options);
    context->localization().setLanguage(language);
    replaceBattleEvents(*context);
    return context;
}

Settings settingsIn(const std::filesystem::path& data, const std::filesystem::path& saves) {
    Settings settings = loadSettings(data / "config" / "client.json");
    settings.saveDirectory = saves;
    return settings;
}

}

Game::Game(std::filesystem::path dataDirectory, const std::filesystem::path& assetDirectory,
           std::filesystem::path saveDirectory)
    : dataDirectory_(std::move(dataDirectory)),
      saveDirectory_(saveDirectory.empty() ? dataDirectory_ / "saves" : std::move(saveDirectory)),
      settings_(settingsIn(dataDirectory_, saveDirectory_)),
      context_(makeContext(dataDirectory_, settings_.language)),
      overworld_(std::make_unique<Overworld>(*context_, settings_, cues_)),
      editor_(dataDirectory_, assetDirectory / "bindings") {
    relabel();
}

std::string Game::text(const std::string& key, const pokelib::TextParams& params) const {
    return context_->localization().text(key, params);
}

void Game::relabel() {
    title_ = {text("ui.title"), text("ui.press_start"), text("ui.controls"), {}, 0};
    editor_.setTranslator([this](const std::string& key) { return text(key); });
    if (context_->saveSlots(saveDirectory_)->exists("slot1"))
        title_.entries = {text("ui.continue"), text("ui.new_game")};
}

void Game::titleStep(Command command) {
    if (!title_.entries.empty() && (command == Command::Up || command == Command::Down)) {
        title_.cursor = 1 - title_.cursor;
        cues_.push_back({"cursor", {}});
    }
    if (command != Command::Confirm && command != Command::Menu) return;
    cues_.push_back({"select", {}});
    if (!title_.entries.empty() && title_.cursor == 0) load();
    else started_ = true;
}

void Game::load() {
    try {
        overworld_ = std::make_unique<Overworld>(*context_, settings_, cues_,
                                                 context_->saveSlots(saveDirectory_)->load("slot1"));
        started_ = true;
    } catch (const std::exception& error) {
        title_.prompt = text("ui.load_failed", {{"error", error.what()}});
        title_.entries.clear();
    }
}

Mode Game::mode() const noexcept {
    if (battle_) return Mode::Battle;
    return started_ ? Mode::Overworld : Mode::Title;
}

void Game::update(float seconds, const Input& input) {
    if (input.command == Command::Debug) {
        debugging_ = !debugging_;
        return;
    }
    if (debugging_) {
        if (input.action.type == DebugAction::Type::Close) {
            debugging_ = false;
            return;
        }
        debugStep(input);
        if (mode() == Mode::Battle) play(seconds, Command::None);
        return;
    }
    play(seconds, input.command);
}

void Game::play(float seconds, Command command) {
    switch (mode()) {
    case Mode::Title:
        titleStep(command);
        break;
    case Mode::Overworld:
        battle_ = overworld_->update(seconds, command);
        break;
    case Mode::Battle:
        battle_->update(seconds, command);
        if (const auto& result = battle_->result()) {
            const pokelib::BattleFinished finished = *result;
            battle_.reset();
            overworld_->finish(finished);
            if (pendingReload_) reload();
        }
        break;
    }
}

void Game::debugStep(const Input& input) {
    if (input.command == Command::NewGame && !editor_.typing()) {
        restart();
        return;
    }
    switch (editor_.update(input)) {
    case EditKind::None:
        break;
    case EditKind::Restart:
        restart();
        break;
    case EditKind::Assets:
        ++assetRevision_;
        editor_.setStatus(text("ui.debug_applied", {{"file", editor_.currentFile()}}));
        if (!pendingReload_) editor_.accept();
        break;
    case EditKind::Data:
        if (battle_) {
            pendingReload_ = true;
            editor_.setStatus(text("ui.debug_pending"));
        } else {
            reload();
        }
        break;
    }
}

void Game::reload() {
    pendingReload_ = false;
    try {
        Settings settings = settingsIn(dataDirectory_, saveDirectory_);
        auto context = makeContext(dataDirectory_, settings.language);
        const std::string saved = context_->saveService().serialize(overworld_->state());
        auto overworld =
            std::make_unique<Overworld>(*context, settings, cues_, context->saveService().deserializeState(saved));
        overworld_ = std::move(overworld);
        context_ = std::move(context);
        settings_ = std::move(settings);
        editor_.accept();
        relabel();
        editor_.setStatus(text("ui.debug_applied", {{"file", editor_.currentFile()}}));
    } catch (const std::exception& error) {
        editor_.revert();
        editor_.setStatus(text("ui.debug_rejected", {{"error", error.what()}}));
    }
}

void Game::restart() {
    if (battle_) {
        editor_.setStatus(text("ui.debug_busy"));
        return;
    }
    try {
        overworld_ = std::make_unique<Overworld>(*context_, settings_, cues_);
        editor_.setStatus(text("ui.debug_restarted"));
    } catch (const std::exception& error) {
        editor_.setStatus(text("ui.debug_rejected", {{"error", error.what()}}));
    }
}

void Game::rejectAssets(const std::string& error) {
    editor_.revert();
    ++assetRevision_;
    editor_.setStatus(text("ui.debug_rejected", {{"error", error}}));
}

}
