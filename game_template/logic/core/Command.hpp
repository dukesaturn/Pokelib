#pragma once

#include <string>

namespace game::logic {

enum class Command { None, Up, Down, Left, Right, Confirm, Back, Heal, Journal, Map, Menu, Debug, Insert, Remove, NewGame };

struct DebugAction {
    enum class Type {
        None, Tab, Item, Field, Minus, Plus, Segment, Add, Remove, Pick, ClosePicker, Duplicate, Delete,
        FocusList, FocusForm, Close
    };
    Type type = Type::None;
    int index = -1;
    int choice = -1;
};

struct Input {
    Command command = Command::None;
    std::string typed;
    bool erase = false;
    bool fast = false;
    DebugAction action;
};

}
