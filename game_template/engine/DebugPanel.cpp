#include "engine/DebugPanel.hpp"

#include <algorithm>

namespace game::engine {
namespace {

using logic::DebugAction;
using logic::DebugFieldKind;
using Type = logic::DebugAction::Type;

constexpr float kRow = 34.0F;
constexpr float kTop = 112.0F;
constexpr float kSideX = 24.0F;
constexpr float kSideWidth = 196.0F;
constexpr float kListX = 232.0F;
constexpr float kListWidth = 268.0F;
constexpr float kFormX = 512.0F;

constexpr Color kBack{22, 22, 34, 250};
constexpr Color kPanel{34, 34, 52, 255};
constexpr Color kControl{52, 54, 80, 255};
constexpr Color kAccent{82, 120, 232, 255};
constexpr Color kText{236, 238, 248, 255};
constexpr Color kMuted{146, 150, 176, 255};
constexpr Color kWarn{214, 78, 86, 255};
constexpr Color kGood{62, 170, 104, 255};

bool hovered(Rectangle area) { return CheckCollisionPointRec(GetMousePosition(), area); }

std::string fit(const Typeface& font, std::string text, float size, float width) {
    if (font.width(text, size) <= width) return text;
    while (!text.empty() && font.width(text + "...", size) > width) {
        do {
            const auto byte = static_cast<unsigned char>(text.back());
            text.pop_back();
            if ((byte & 0xC0U) != 0x80U) break;
        } while (!text.empty());
    }
    return text + "...";
}

void block(Rectangle area, Color color) { DrawRectangleRounded(area, 8.0F / std::min(area.width, area.height), 6, color); }

}

void DebugPanel::draw(const logic::DebugView& view, const Typeface& bold, const Typeface& plain) {
    zones_.clear();
    const auto width = static_cast<float>(GetScreenWidth());
    const auto height = static_cast<float>(GetScreenHeight());
    const float bottom = height - 62.0F;
    const int rows = std::max(1, static_cast<int>((bottom - kTop) / kRow));
    const bool modal = view.picking;

    const auto button = [&](Rectangle area, const std::string& text, Color color, DebugAction action) {
        const bool over = !modal && hovered(area);
        block(area, over ? ColorBrightness(color, 0.18F) : color);
        const std::string shown = fit(plain, text, 21, area.width - 12);
        plain.write(shown, area.x + (area.width - plain.width(shown, 21)) / 2, area.y + (area.height - 23) / 2, 21, kText);
        zones_.push_back({area, action});
    };
    const auto searchBox = [&](Rectangle area, const std::string& filter, bool focused, Type focus) {
        block(area, kControl);
        if (focused) DrawRectangleLinesEx(area, 2, kAccent);
        const std::string text = filter.empty() && !focused ? view.searchLabel : filter + (focused ? "_" : "");
        plain.write(fit(plain, text, 21, area.width - 20), area.x + 10, area.y + 5, 21, filter.empty() ? kMuted : kText);
        zones_.push_back({area, {focus, -1, -1}});
    };

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), kBack);
    bold.write(view.title, kSideX, 18, 34, kText);
    button({width - 144, 18, 120, 34}, view.closeLabel, kControl, {Type::Close, -1, -1});

    for (int i = 0; i < static_cast<int>(view.tabs.size()); ++i) {
        const Rectangle area{kSideX, 66.0F + static_cast<float>(i) * 40.0F, kSideWidth, 34};
        button(area, view.tabs[static_cast<std::size_t>(i)], i == view.tab ? kAccent : kPanel, {Type::Tab, i, -1});
    }

    if (view.tab != lastTab_) listScroll_ = 0;
    lastTab_ = view.tab;
    const float formX = view.quick ? kListX : kFormX;
    const float formWidth = width - formX - 24;

    if (!view.quick) {
        searchBox({kListX, 66, kListWidth, 34}, view.listFilter, view.focus == logic::DebugFocus::List, Type::FocusList);
        const int count = static_cast<int>(view.items.size());
        const int listRows = rows - 1;
        if (view.item != lastItem_) {
            if (view.item >= 0 && view.item < listScroll_) listScroll_ = view.item;
            if (view.item >= listScroll_ + listRows) listScroll_ = view.item - listRows + 1;
            lastItem_ = view.item;
        }
        listScroll_ = std::clamp(listScroll_, 0, std::max(0, count - listRows));
        for (int i = listScroll_; i < std::min(count, listScroll_ + listRows); ++i) {
            const auto& item = view.items[static_cast<std::size_t>(i)];
            const Rectangle area{kListX, kTop + static_cast<float>(i - listScroll_) * kRow, kListWidth - 10, kRow - 3};
            const bool over = !modal && hovered(area);
            block(area, i == view.item ? kAccent : over ? kControl : kPanel);
            plain.write(fit(plain, item.label, 22, area.width - 20), area.x + 10, area.y + 4, 22, kText);
            zones_.push_back({area, {Type::Item, i, -1}});
        }
        if (count > listRows) {
            const float track = static_cast<float>(listRows) * kRow;
            const float size = std::max(24.0F, track * static_cast<float>(listRows) / static_cast<float>(count));
            const float at = (track - size) * static_cast<float>(listScroll_) / static_cast<float>(count - listRows);
            block({kListX + kListWidth - 6, kTop + at, 6, size}, kMuted);
        }
        const float y = bottom - kRow + 2;
        button({kListX, y, 128, 30}, view.duplicateLabel, kControl, {Type::Duplicate, -1, -1});
        button({kListX + 136, y, 122, 30}, view.deleteLabel, kWarn, {Type::Delete, -1, -1});
    }

    bold.write(fit(bold, view.formTitle, 28, formWidth - 260), formX, 68, 28, kText);
    if (!view.quick)
        searchBox({width - 264, 66, 240, 34}, view.formFilter, view.focus == logic::DebugFocus::Form, Type::FocusForm);

    if (view.formTitle != lastForm_) formScroll_ = 0;
    lastForm_ = view.formTitle;
    const int count = static_cast<int>(view.fields.size());
    const float rowHeight = view.quick ? 56.0F : kRow;
    const int formRows = std::max(1, static_cast<int>((bottom - kTop) / rowHeight));
    formScroll_ = std::clamp(formScroll_, 0, std::max(0, count - formRows));
    for (int i = formScroll_; i < std::min(count, formScroll_ + formRows); ++i) {
        const auto& field = view.fields[static_cast<std::size_t>(i)];
        const float y = kTop + static_cast<float>(i - formScroll_) * rowHeight;
        const float indent = static_cast<float>(field.depth) * 22.0F;
        const float x = formX + indent;
        const bool section = field.kind == DebugFieldKind::Section;
        block({x, y, formWidth - indent - 12, rowHeight - 4}, section ? kControl : kPanel);
        const float middle = y + (rowHeight - 30) / 2;
        const float valueX = formX + (view.quick ? 250.0F : 300.0F);
        const float right = formX + formWidth - 20;
        const float labelWidth = section ? formWidth - indent - 170 : valueX - x - 16;
        std::string label = field.label;
        if (section && !field.value.empty()) label += "  -  " + field.value;
        (section ? bold : plain).write(fit(section ? bold : plain, label, 22, labelWidth), x + 10, middle + 3, 22,
                                       section ? kText : kMuted);
        float edge = right;
        if (field.removable) {
            button({edge - 28, middle, 28, 28}, "X", kWarn, {Type::Remove, i, -1});
            edge -= 36;
        }
        const float room = std::min(360.0F, edge - valueX);
        switch (field.kind) {
        case DebugFieldKind::Section:
            if (field.addable) button({edge - 110, middle, 110, 28}, view.addLabel, kGood, {Type::Add, i, -1});
            break;
        case DebugFieldKind::Number:
            button({valueX, middle, 34, 28}, "-", kControl, {Type::Minus, i, -1});
            button({valueX + 38, middle, 120, 28}, field.value, kControl, {Type::Field, i, -1});
            button({valueX + 162, middle, 34, 28}, "+", kControl, {Type::Plus, i, -1});
            break;
        case DebugFieldKind::Toggle:
            button({valueX, middle, 72, 28}, field.value == "1" ? "ON" : "OFF", field.value == "1" ? kGood : kControl,
                   {Type::Field, i, -1});
            break;
        case DebugFieldKind::Choice:
            button({valueX, middle, room, 28}, field.value + "  v", kControl, {Type::Field, i, -1});
            break;
        case DebugFieldKind::Text:
            button({valueX, middle, room, 28}, field.value, kControl, {Type::Field, i, -1});
            break;
        case DebugFieldKind::Segment: {
            const int options = static_cast<int>(field.options.size());
            const float each = (edge - valueX) / static_cast<float>(std::max(1, options));
            for (int option = 0; option < options; ++option)
                button({valueX + each * static_cast<float>(option), middle, each - 6, 30},
                       field.options[static_cast<std::size_t>(option)], option == field.selected ? kAccent : kControl,
                       {Type::Segment, i, option});
            break;
        }
        case DebugFieldKind::Button:
            button({valueX, middle, 220, 30}, field.label, kGood, {Type::Field, i, -1});
            break;
        }
    }
    if (count > formRows) {
        const float track = static_cast<float>(formRows) * rowHeight;
        const float size = std::max(24.0F, track * static_cast<float>(formRows) / static_cast<float>(count));
        const float at = (track - size) * static_cast<float>(formScroll_) / static_cast<float>(count - formRows);
        block({width - 30, kTop + at, 6, size}, kMuted);
    }

    plain.write(view.status, kSideX, height - 54, 22, kText);
    plain.write(view.help, kSideX, height - 28, 19, kMuted);

    if (view.editing) {
        const Rectangle area{kListX, height - 118, width - kListX - 24, 52};
        block(area, kAccent);
        bold.write(fit(bold, view.prompt + ": " + view.buffer + "_", 26, area.width - 30), area.x + 14, area.y + 10, 26,
                   kText);
    }

    if (!view.picking) return;
    zones_.clear();
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{0, 0, 0, 160});
    const Rectangle box{width / 2 - 250, 60, 500, height - 120};
    zones_.push_back({{0, 0, width, height}, {Type::ClosePicker, -1, -1}});
    zones_.push_back({box, {}});
    block(box, kBack);
    DrawRectangleLinesEx(box, 2, kAccent);
    bold.write(view.pickerTitle, box.x + 20, box.y + 14, 28, kText);
    block({box.x + 20, box.y + 52, box.width - 40, 34}, kControl);
    plain.write(view.pickerFilter.empty() ? view.searchLabel : view.pickerFilter + "_", box.x + 30, box.y + 57, 21,
                view.pickerFilter.empty() ? kMuted : kText);
    const int options = static_cast<int>(view.options.size());
    const int pickerRows = static_cast<int>((box.height - 110) / kRow);
    pickerScroll_ = std::clamp(pickerScroll_, 0, std::max(0, options - pickerRows));
    for (int i = pickerScroll_; i < std::min(options, pickerScroll_ + pickerRows); ++i) {
        const auto& option = view.options[static_cast<std::size_t>(i)];
        const Rectangle area{box.x + 20, box.y + 96 + static_cast<float>(i - pickerScroll_) * kRow, box.width - 40,
                             kRow - 3};
        block(area, hovered(area) ? kAccent : kPanel);
        plain.write(option.label, area.x + 10, area.y + 4, 22, kText);
        plain.write(option.detail, area.x + area.width - plain.width(option.detail, 18) - 10, area.y + 6, 18, kMuted);
        zones_.push_back({area, {Type::Pick, i, -1}});
    }
}

logic::DebugAction DebugPanel::input(const logic::DebugView& view) {
    const int wheel = -static_cast<int>(GetMouseWheelMove() * 3.0F);
    if (wheel != 0) {
        if (view.picking) pickerScroll_ += wheel;
        else if (!view.quick && GetMousePosition().x < kFormX) listScroll_ += wheel;
        else formScroll_ += wheel;
    }
    if (!view.picking) pickerScroll_ = 0;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        for (auto zone = zones_.rbegin(); zone != zones_.rend(); ++zone)
            if (hovered(zone->area)) return zone->action;
    return {};
}

}
