#include "engine/Hud.hpp"


#include <algorithm>
#include <array>
#include <cmath>

namespace game::engine {
namespace {

constexpr Color kPaper{255, 255, 255, 250};
constexpr Color kPaperShade{232, 236, 246, 255};
constexpr Color kInk{30, 22, 42, 255};
constexpr Color kEdge{30, 22, 42, 255};
constexpr Color kAccent{30, 22, 42, 255};
constexpr Color kText{36, 30, 52, 255};
constexpr Color kDim{112, 112, 134, 255};
constexpr Color kLight{252, 250, 244, 255};
constexpr Color kGood{62, 196, 98, 255};
constexpr Color kPick{30, 22, 42, 255};
constexpr Color kBar{62, 142, 232, 255};

void rounded(Rectangle area, float radius, Color color) {
    const float roundness = std::min(1.0F, 2.0F * radius / std::min(area.width, area.height));
    DrawRectangleRounded(area, roundness, 8, color);
}

void card(Rectangle area, Color fill, float radius = 16.0F) {
    rounded({area.x + 3, area.y + 6, area.width, area.height}, radius, Fade(BLACK, 0.25F));
    rounded({area.x - 3, area.y - 3, area.width + 6, area.height + 6}, radius + 3, kInk);
    rounded(area, radius, fill);
}

void panel(Rectangle area, Color edge = kEdge) {
    card(area, kPaper);
    rounded({area.x + 8, area.y + 10, 8, area.height - 20}, 4, edge);
}

void gauge(Rectangle area, float ratio, Color color) {
    rounded({area.x - 2, area.y - 2, area.width + 4, area.height + 4}, area.height, kInk);
    rounded(area, area.height, kPaperShade);
    if (ratio > 0.0F)
        rounded({area.x, area.y, std::max(area.height, area.width * std::min(1.0F, ratio)), area.height}, area.height,
                color);
}

}

void drawClouds(float time) {
    constexpr std::array<std::array<float, 3>, 6> kClouds{
        {{80, 70, 1.1F}, {360, 30, 0.7F}, {620, 95, 0.9F}, {880, 45, 1.25F}, {1150, 110, 0.75F}, {1390, 60, 1.0F}}};
    const float span = static_cast<float>(GetScreenWidth()) + 320.0F;
    for (const auto& [start, height, size] : kClouds) {
        const float x = std::fmod(start + time * 6.0F * size, span) - 160.0F;
        const auto puff = [&](float dx, float dy, float radius) {
            DrawCircleV({x + dx * size, height + dy * size}, radius * size, Color{255, 255, 255, 255});
        };
        DrawEllipse(static_cast<int>(x), static_cast<int>(height + 20.0F * size), 92.0F * size, 17.0F * size,
                    Color{214, 236, 252, 255});
        puff(-42, 8, 24);
        puff(-8, -8, 36);
        puff(32, 2, 30);
        puff(62, 14, 17);
        puff(8, 10, 28);
    }
}

void drawSky(Color top, Color bottom) {
    DrawRectangleGradientV(0, 0, GetScreenWidth() * 2, GetScreenHeight() * 2, top, bottom);
}

void Hud::signpost(const logic::WayView& way, Vector2 at) const {
    const float width = bold_.width(way.name, 28) + 76.0F;
    const float x = std::clamp(at.x - width / 2.0F, 16.0F, static_cast<float>(GetScreenWidth()) - width - 16.0F);
    const float y = std::clamp(at.y - 22.0F, 112.0F, static_cast<float>(GetScreenHeight()) - 150.0F);
    card({x, y, width, 44.0F}, kPaper, 14);
    bold_.write(way.name, x + 56.0F, y + 6.0F, 28, kText);
    const Vector2 centre{x + 30.0F, y + 22.0F};
    const Vector2 aim = way.towardX == 0 && way.towardY == 0
                            ? Vector2{0.0F, -1.0F}
                            : Vector2{static_cast<float>(way.towardX), static_cast<float>(way.towardY)};
    const Vector2 tip{centre.x + aim.x * 13.0F, centre.y + aim.y * 13.0F};
    const Vector2 left{centre.x - aim.x * 7.0F + aim.y * 11.0F, centre.y - aim.y * 7.0F - aim.x * 11.0F};
    const Vector2 right{centre.x - aim.x * 7.0F - aim.y * 11.0F, centre.y - aim.y * 7.0F + aim.x * 11.0F};
    DrawTriangle(tip, left, right, kBar);
}

Hud::Hud(const std::filesystem::path& assetDirectory)
    : bold_(assetDirectory / "fonts" / "Rajdhani-Bold.ttf"), plain_(assetDirectory / "fonts" / "Rajdhani-SemiBold.ttf"),
      logo_(LoadTexture((assetDirectory / "title_logo.png").string().c_str())) {
    GenTextureMipmaps(&logo_);
    SetTextureFilter(logo_, TEXTURE_FILTER_TRILINEAR);
    SetTextureWrap(logo_, TEXTURE_WRAP_CLAMP);
}

Hud::~Hud() { UnloadTexture(logo_); }

void Hud::backdrop() const {
    drawSky({58, 36, 100, 255}, {255, 170, 92, 255});
    const float width = static_cast<float>(GetScreenWidth());
    DrawCircleGradient({width / 2, 430.0F}, 320, Fade(Color{255, 214, 130, 255}, 0.7F), Fade(ORANGE, 0.0F));
    DrawCircle(GetScreenWidth() / 2, 430, 140, Color{255, 216, 136, 255});
    DrawEllipse(GetScreenWidth() / 5, 640, width * 0.55F, 200, Color{170, 92, 62, 255});
    DrawEllipse(GetScreenWidth() * 4 / 5, 680, width * 0.6F, 220, Color{128, 66, 58, 255});
    DrawEllipse(GetScreenWidth() / 2, 780, width * 0.8F, 190, Color{84, 44, 52, 255});
}

void Hud::title(const logic::TitleView& view, float time) const {
    const float width = static_cast<float>(GetScreenWidth());
    const float height = static_cast<float>(GetScreenHeight());
    constexpr float kLogoWidth = 440.0F;
    const float logoHeight = kLogoWidth * static_cast<float>(logo_.height) / static_cast<float>(std::max(1, logo_.width));
    DrawTexturePro(logo_, {0.0F, 0.0F, static_cast<float>(logo_.width), static_cast<float>(logo_.height)},
                   {(width - kLogoWidth) / 2, 28.0F, kLogoWidth, logoHeight}, {}, 0.0F, WHITE);
    const float left = (width - bold_.width(view.title, 84)) / 2;
    const float top = 22.0F + logoHeight;
    for (int step = 0; step < 16; ++step) {
        const float angle = static_cast<float>(step) / 16.0F * 2.0F * PI;
        bold_.write(view.title, left + std::cos(angle) * 6.0F, top + std::sin(angle) * 6.0F + 3.0F, 84,
                    Color{28, 62, 122, 255});
    }
    bold_.write(view.title, left, top, 84, Color{255, 203, 5, 255});
    const float pulse = 0.65F + 0.35F * std::sin(time * 4.0F);
    if (view.entries.empty())
        bold_.write(view.prompt, (width - bold_.width(view.prompt, 44)) / 2, 560, 44, Fade(kLight, pulse));
    for (std::size_t i = 0; i < view.entries.size(); ++i) {
        const bool selected = static_cast<int>(i) == view.cursor;
        const float y = 550.0F + static_cast<float>(i) * 54.0F;
        card({width / 2 - 160, y, 320, 44}, selected ? kPick : kPaper, 14);
        bold_.write(view.entries[i], (width - bold_.width(view.entries[i], 32)) / 2, y + 6, 32,
                    selected ? kLight : kText);
    }
    plain_.write(view.controls, (width - plain_.width(view.controls, 22)) / 2, height - 36, 22, kLight);
}

void Hud::message(const std::string& text) const {
    const float width = static_cast<float>(GetScreenWidth());
    const float height = static_cast<float>(GetScreenHeight());
    panel({32, height - 116, width - 64, 90}, kAccent);
    bold_.write(text, 72, height - 90, 36, kText);
}

void Hud::world(const logic::WorldView& view) const {
    const float width = static_cast<float>(GetScreenWidth());
    panel({24, 20, 330, 76});
    bold_.write(view.mapName, 52, 24, 38, kText);
    plain_.write(view.money, 52, 62, 24, kEdge);
    if (!view.hint.empty()) {
        panel({width - 300, 20, 272, 50}, kAccent);
        bold_.write(view.hint, width - 266, 30, 28, kText);
    }
    if (!view.message.empty()) message(view.message);
}

void Hud::health(const logic::BattleView& view, const logic::FighterView& fighter, float time) const {
    const float width = 340.0F;
    const bool ally = fighter.side == 0;
    const float height = ally ? 82.0F : 68.0F;
    const float x = ally ? static_cast<float>(GetScreenWidth()) - width - 26.0F - (fighter.slot == 0 ? 26.0F : 0.0F)
                         : 26.0F + (fighter.slot == 0 ? 26.0F : 0.0F);
    const float y = (ally ? static_cast<float>(GetScreenHeight()) - 390.0F : 22.0F) +
                    static_cast<float>(fighter.slot) * (ally ? 94.0F : 80.0F);
    const bool acting = view.acting && view.acting->side == fighter.side && view.acting->slot == fighter.slot;
    const bool targeted = view.target && view.target->side == fighter.side && view.target->slot == fighter.slot;
    if (acting || targeted) {
        const float reach = 7.0F + 2.0F * std::sin(time * 8.0F);
        rounded({x - reach, y - reach, width + reach * 2, height + reach * 2}, 16 + reach, kInk);
        rounded({x - 4, y - 4, width + 8, height + 8}, 20, kPaper);
    }
    panel({x, y, width, height}, ally ? kAccent : kEdge);
    bold_.write(fighter.name, x + 30, y + 3, 32, fighter.fainted ? kDim : kText);
    plain_.write(view.levelLabel + " " + std::to_string(fighter.level), x + width - 84, y + 9, 24, kDim);
    const float ratio = static_cast<float>(fighter.hp) / static_cast<float>(std::max(1, fighter.maxHp));
    const Color bar = ratio > 0.5F ? kGood : ratio > 0.2F ? Color{245, 180, 30, 255} : Color{232, 66, 66, 255};
    bold_.write(view.hpLabel, x + 26, y + 37, 22, kEdge);
    gauge({x + 58, y + 43, 180, 12}, ratio, bar);
    bold_.write(std::to_string(fighter.hp) + "/" + std::to_string(fighter.maxHp), x + 250, y + 37, 24, kText);
    if (fighter.experience >= 0.0F) {
        bold_.write(view.expLabel, x + 26, y + 58, 18, kText);
        gauge({x + 58, y + 65, 262, 6}, fighter.experience - std::floor(fighter.experience), kBar);
    }
    if (!fighter.status.empty()) plain_.write(fighter.status, x + 170, y + 10, 20, Color{214, 50, 120, 255});
}

void Hud::menu(const logic::MenuView& view, const Assets& assets, float time) const {
    const float width = static_cast<float>(GetScreenWidth());
    const float top = static_cast<float>(GetScreenHeight()) - 196.0F;
    panel({32, top, width - 64, 176}, kAccent);
    bold_.write(view.title, 66, top + 6, 32, kEdge);
    const int first = std::max(0, view.cursor / 2 * 2 - 2);
    const int last = std::min(static_cast<int>(view.entries.size()), first + 4);
    for (int i = first; i < last; ++i) {
        const auto& entry = view.entries[static_cast<std::size_t>(i)];
        const bool selected = i == view.cursor;
        const float x = 66 + static_cast<float>((i - first) % 2) * (width - 132) / 2;
        const float y = top + 48 + static_cast<float>((i - first) / 2) * 60;
        const Rectangle box{x, y, (width - 164) / 2, 52};
        card(box, selected ? kPick : kPaperShade, 14);
        const Color color = !entry.enabled ? Fade(kDim, 0.6F) : selected ? kLight : kText;
        if (!entry.typeId.empty()) {
            const Color type = assets.typeColor(entry.typeId);
            rounded({x + 14, y + 8, 16, 36}, 8, type);
        }
        const float wobble = selected ? std::sin(time * 6.0F) * 2.0F : 0.0F;
        bold_.write(entry.label, x + 46 + wobble, entry.detail.empty() ? y + 10 : y + 1, 32, color);
        plain_.write(entry.detail, x + 46 + wobble, y + 29, 21, color);
    }
}

void Hud::battle(const logic::BattleView& view, const Assets& assets, float time) const {
    for (const auto& fighter : view.fighters) health(view, fighter, time);
    if (view.menu) menu(*view.menu, assets, time);
    else if (!view.message.empty()) message(view.message);
}

void Hud::banner(const std::string& text, float age) const {
    const float width = static_cast<float>(GetScreenWidth());
    const float enter = std::clamp((age - 1.45F) / 0.3F, 0.0F, 1.0F);
    const float leave = std::clamp((age - logic::kIntroSeconds + 0.25F) / 0.25F, 0.0F, 1.0F);
    if (enter <= 0.0F) return;
    const float wide = std::max(560.0F, bold_.width(text, 48) + 120.0F);
    const float x = (width - wide) / 2 - width * (1.0F - enter) * (1.0F - enter) + width * leave * leave;
    panel({x, static_cast<float>(GetScreenHeight()) - 170.0F, wide, 96}, kEdge);
    bold_.write(text, x + (wide - bold_.width(text, 48)) / 2, static_cast<float>(GetScreenHeight()) - 146.0F, 48, kText);
}

void Hud::evolution(const logic::EvolutionView& view) const {
    const auto width = static_cast<float>(GetScreenWidth());
    const auto height = static_cast<float>(GetScreenHeight());
    panel({150, height - 150, width - 300, 90});
    bold_.write(view.message, 196, height - 126, 34, kText);
    if (!view.help.empty()) plain_.write(view.help, 196, height - 44, 24, kLight);
}

void Hud::journal(const logic::JournalView& view) const {
    const float width = static_cast<float>(GetScreenWidth());
    panel({150, 100, width - 300, static_cast<float>(GetScreenHeight()) - 200}, kAccent);
    bold_.write(view.title, 196, 112, 44, kEdge);
    float y = 180;
    if (view.quests.empty()) plain_.write(view.empty, 196, y, 30, kDim);
    for (const auto& quest : view.quests) {
        bold_.write(quest.name, 196, y, 34, quest.completed ? kDim : kText);
        plain_.write(quest.status, width - 340, y + 6, 24, kEdge);
        y += 46;
        for (const auto& objective : quest.objectives) {
            DrawCircle(220, static_cast<int>(y) + 13, 7, objective.done ? kGood : kDim);
            plain_.write(objective.text, 242, y, 26, objective.done ? kDim : kText);
            y += 34;
        }
        y += 18;
    }
}

void Hud::pause(const logic::PauseView& view, const Assets& assets) const {
    constexpr int kRows = 9;
    const float width = static_cast<float>(GetScreenWidth());
    const float height = static_cast<float>(GetScreenHeight());
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(Color{12, 8, 24, 255}, 0.72F));
    if (view.dex) {
        pokedex(view, assets);
        return;
    }
    panel({40, 30, width - 80, 66});
    bold_.write(view.title, 76, 38, 42, kEdge);
    const int count = static_cast<int>(view.entries.size());
    const int first = std::clamp(view.cursor - kRows / 2, 0, std::max(0, count - kRows));
    for (int i = first; i < std::min(count, first + kRows); ++i) {
        const auto& entry = view.entries[static_cast<std::size_t>(i)];
        const bool selected = i == view.cursor;
        const float y = 114.0F + static_cast<float>(i - first) * 58.0F;
        card({44, y, 520, 48}, entry.marked ? Color{150, 228, 164, 255} : selected ? kPick : kPaper, 14);
        if (!entry.typeId.empty()) rounded({62, y + 8, 14, 32}, 7, assets.typeColor(entry.typeId));
        const bool tall = entry.health >= 0.0F;
        bold_.write(entry.label, 92, tall ? y - 1 : y + 8, 31, selected && !entry.marked ? kLight : kText);
        plain_.write(entry.detail, tall ? 92 : 544 - plain_.width(entry.detail, 24), tall ? y + 27 : y + 12,
                     tall ? 20 : 24, selected && !entry.marked ? Fade(kLight, 0.8F) : kDim);
        if (tall) {
            gauge({386, y + 19, 146, 10}, entry.health, entry.health > 0.5F ? kGood : entry.health > 0.2F ? GOLD : RED);
        }
    }
    if (!view.facts.empty()) {
        panel({600, 114, width - 640, height - 222}, kAccent);
        const float step = view.facts.size() > 12 ? 26.0F : 34.0F;
        for (std::size_t i = 0; i < view.facts.size(); ++i) {
            const float y = 126.0F + static_cast<float>(i) * step;
            plain_.write(view.facts[i].first, 640, y, 25, kDim);
            bold_.write(view.facts[i].second, 800, y, 25, kText);
        }
    }
    if (!view.message.empty()) {
        panel({44, height - 100, width - 88, 46});
        bold_.write(view.message, 76, height - 94, 28, kText);
    }
    plain_.write(view.help, 56, height - 36, 22, kLight);
}

void Hud::pokedex(const logic::PauseView& view, const Assets& assets) const {
    constexpr int kRows = 5;
    constexpr Color kShell{214, 40, 52, 255};
    constexpr Color kShellDark{160, 24, 40, 255};
    constexpr Color kBezel{212, 216, 224, 255};
    constexpr Color kGlass{206, 236, 246, 255};
    constexpr Color kScreen{30, 62, 54, 255};
    constexpr Color kPixel{176, 240, 182, 255};
    const auto& dex = *view.dex;
    const auto lamp = [](float x, float y, float radius, Color color) {
        DrawCircle(static_cast<int>(x), static_cast<int>(y), radius + 3.0F, kInk);
        DrawCircle(static_cast<int>(x), static_cast<int>(y), radius, color);
        DrawCircle(static_cast<int>(x - radius * 0.3F), static_cast<int>(y - radius * 0.3F), radius * 0.28F,
                   Fade(WHITE, 0.8F));
    };

    card({30, 24, 1220, 650}, kShell, 30);
    rounded({30, 112, 1220, 8}, 4, kShellDark);
    rounded({626, 130, 14, 528}, 7, kShellDark);
    DrawCircle(96, 70, 40, kInk);
    DrawCircle(96, 70, 37, WHITE);
    lamp(96, 70, 28, Color{56, 158, 240, 255});
    lamp(170, 52, 10, Color{240, 70, 70, 255});
    lamp(206, 52, 10, Color{250, 206, 60, 255});
    lamp(242, 52, 10, Color{80, 210, 100, 255});
    bold_.write(view.title, 290, 44, 48, kLight);
    bold_.write(dex.seen, 920, 56, 30, kLight);
    bold_.write(dex.caught, 1090, 56, 30, kLight);

    card({62, 140, 536, 396}, kBezel, 22);
    lamp(310, 158, 6, Color{214, 40, 52, 255});
    lamp(350, 158, 6, Color{214, 40, 52, 255});
    card({90, 178, 480, 290}, kGlass, 14);
    DrawEllipse(330, 438, 150, 18, Fade(kInk, 0.15F));
    if (!dex.known) bold_.write("?", 330 - bold_.width("?", 190) / 2, 222, 190, kDim);
    lamp(110, 500, 16, Color{214, 40, 52, 255});
    for (int i = 0; i < 4; ++i) rounded({462, 484.0F + static_cast<float>(i) * 11.0F, 100, 5}, 2.5F, kInk);
    bold_.write(dex.number + "  " + dex.name, 146, 481, 36, kText);

    float x = 62;
    for (const auto& [id, label] : dex.types) {
        const float wide = bold_.width(label, 28) + 36;
        card({x, 556, wide, 36}, assets.typeColor(id), 18);
        bold_.write(label, x + 18, 559, 28, kLight);
        x += wide + 18;
    }
    rounded({70, 618, 110, 22}, 11, kInk);
    rounded({200, 618, 110, 22}, 11, kInk);
    card({520, 594, 46, 46}, kInk, 8);
    rounded({528, 614, 30, 6}, 3, kBezel);
    rounded({540, 602, 6, 30}, 3, kBezel);

    card({668, 140, 550, 228}, kBezel, 18);
    const int count = static_cast<int>(view.entries.size());
    const int first = std::clamp(view.cursor - kRows / 2, 0, std::max(0, count - kRows));
    for (int i = first; i < std::min(count, first + kRows); ++i) {
        const auto& entry = view.entries[static_cast<std::size_t>(i)];
        const float y = 150.0F + static_cast<float>(i - first) * 43.0F;
        rounded({678, y, 530, 39}, 9, i == view.cursor ? kPick : kPaper);
        bold_.write(entry.label, 726, y + 5, 30, i == view.cursor ? kLight : kText);
        if (!entry.detail.empty()) {
            const Vector2 ball{702, y + 19.5F};
            DrawCircleV(ball, 13, kInk);
            DrawCircleSector(ball, 10, 180, 360, 16, kShell);
            DrawCircleSector(ball, 10, 0, 180, 16, WHITE);
            DrawRectangle(692, static_cast<int>(y) + 18, 20, 3, kInk);
            DrawCircleV(ball, 4, kInk);
            DrawCircleV(ball, 2, WHITE);
        }
    }

    card({668, 382, 550, 126}, kPaper, 14);
    for (std::size_t i = 0; i < dex.measures.size(); ++i) {
        const bool wide = i >= 4;
        const float left = wide || i % 2 == 0 ? 684.0F : 920.0F;
        const float top = 388.0F + static_cast<float>(wide ? i - 2 : i / 2) * 29.0F;
        const auto& [label, value] = dex.measures[i];
        plain_.write(label, left, top + 2, 21, kDim);
        const float at = left + std::max(70.0F, plain_.width(label, 21) + 12);
        const float room = (wide ? 1204.0F : left + 230.0F) - at;
        float size = 24.0F;
        while (size > 14.0F && bold_.width(value, size) > room) size -= 1.0F;
        bold_.write(value, at, top + (24.0F - size) / 2, size, kText);
    }

    card({668, 522, 550, 138}, kScreen, 14);
    std::string line;
    std::string word;
    float y = 530;
    const auto flush = [&] {
        plain_.write(line, 688, y, 25, kPixel);
        line.clear();
        y += 31;
    };
    for (const char letter : dex.description + " ") {
        if (letter != ' ' && letter != '\n') {
            word += letter;
            continue;
        }
        const std::string joined = line.empty() ? word : line + " " + word;
        if (!line.empty() && plain_.width(joined, 25) > 512) {
            flush();
            line = word;
        } else {
            line = joined;
        }
        word.clear();
    }
    if (!line.empty()) flush();

    plain_.write(view.help, 56, 686, 22, kLight);
}

}
