#pragma once

#include <string>
#include <vector>

namespace game::logic {

struct DebugItem {
    std::string label;
    std::string detail;
};

enum class DebugFieldKind { Section, Number, Toggle, Text, Choice, Segment, Button };

struct DebugField {
    DebugFieldKind kind = DebugFieldKind::Text;
    std::string label;
    std::string value;
    int depth = 0;
    bool removable = false;
    bool addable = false;
    std::vector<std::string> options;
    int selected = -1;
};

enum class DebugFocus { List, Form };

struct DebugView {
    std::string title;
    std::string help;
    std::string status;
    std::string listTitle;
    std::string formTitle;
    std::string searchLabel;
    std::string addLabel;
    std::string duplicateLabel;
    std::string deleteLabel;
    std::string closeLabel;
    std::vector<std::string> tabs;
    int tab = 0;
    std::vector<DebugItem> items;
    int item = -1;
    std::vector<DebugField> fields;
    std::string listFilter;
    std::string formFilter;
    DebugFocus focus = DebugFocus::List;
    bool quick = false;
    bool editing = false;
    int editingField = -1;
    std::string prompt;
    std::string buffer;
    bool picking = false;
    std::string pickerTitle;
    std::string pickerFilter;
    std::vector<DebugItem> options;
};

}
