#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace pokelib {

enum class HistoryKind { MoveUsed, SwitchedIn, Fainted };

struct HistoryEntry {
    int turn = 0;
    HistoryKind kind = HistoryKind::MoveUsed;
    int uid = 0;
    std::size_t side = 0;
    std::size_t slot = 0;
    std::string moveId;
    int targetUid = 0;
};

class BattleHistory {
public:
    const std::vector<HistoryEntry>& entries() const noexcept { return entries_; }

    void record(HistoryEntry entry) { entries_.push_back(std::move(entry)); }

    std::optional<HistoryEntry> lastMoveBy(int uid) const {
        for (auto it = entries_.rbegin(); it != entries_.rend(); ++it)
            if (it->kind == HistoryKind::MoveUsed && it->uid == uid) return *it;
        return std::nullopt;
    }

    std::optional<HistoryEntry> lastMove() const {
        for (auto it = entries_.rbegin(); it != entries_.rend(); ++it)
            if (it->kind == HistoryKind::MoveUsed) return *it;
        return std::nullopt;
    }

    std::size_t movesUsedBy(int uid) const {
        std::size_t count = 0;
        for (const HistoryEntry& entry : entries_)
            if (entry.kind == HistoryKind::MoveUsed && entry.uid == uid) ++count;
        return count;
    }

private:
    std::vector<HistoryEntry> entries_;
};

}
