#include <algorithm>

#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class ItemService final : public IItemService {
public:
    ItemService(const IDataRepository& data, const ILocalizationService& loc, std::function<IEventService&()> events)
        : data_(data), loc_(loc), events_(std::move(events)) {}

    bool canUse(const ItemData& item, const Pokemon& target,
                const ItemUseContext& context) const override {
        return std::any_of(item.effects.begin(), item.effects.end(), [&](const ItemEffect& e) {
            return std::visit([&](const auto& effect) { return applicable(effect, item, target, context); }, e);
        });
    }

    ItemUseResult use(const ItemData& item, Pokemon& target,
                      const ItemUseContext& context) const override {
        ItemUseResult result;
        for (const ItemEffect& e : item.effects) {
            std::visit(
                [&](const auto& effect) {
                    if (applicable(effect, item, target, context)) {
                        apply(effect, item, target, context, result);
                        result.used = true;
                    }
                },
                e);
        }
        if (!result.used) result.messages.push_back(loc_.text("message.item.no_effect"));
        return result;
    }

    ItemUseResult useFromBag(Bag& bag, std::string_view itemId, Pokemon& target,
                             const ItemUseContext& context) const override {
        const ItemData& item = data_.item(itemId);
        if (!bag.has(itemId)) {
            ItemUseResult result;
            result.messages.push_back(loc_.text("message.item.not_in_bag"));
            return result;
        }
        ItemUseResult result = use(item, target, context);
        if (result.used && item.category != ItemCategory::HiddenMachine) bag.remove(itemId);
        return result;
    }

    ItemUseResult useOnParty(Player& player, std::string_view itemId, std::size_t partyIndex,
                             const ItemUseContext& context) const override {
        if (partyIndex >= player.party().size()) throw std::out_of_range("there is no Pokemon at that position");
        Pokemon& target = player.partyMember(partyIndex);
        ItemUseResult result = useFromBag(player.bag(), itemId, target, context);
        if (!result.used || !events_) return result;
        IEventService& events = events_();
        const std::string species = target.species().id;
        events.run(player, "item_used", std::string(itemId));
        if (result.levelUp && result.levelUp->levelsGained > 0)
            announceLevelUp(events, player, species, result.levelUp->newLevel, data_.gameConfig().maxLevel,
                            partyIndex);
        if (result.evolvedInto) events.run(player, "evolution", *result.evolvedInto, partyIndex);
        return result;
    }

private:
    std::string nameOf(const Pokemon& p) const {
        return p.nickname().empty() ? loc_.text("species." + p.species().id) : p.nickname();
    }

    bool cures(const std::optional<Status>& cure, const Status& current) const {
        if (current.isNone()) return false;
        if (!cure) return true;
        return data_.statusEffects().effect(current).curedBy(*cure);
    }

    bool applicable(const HealHpEffect&, const ItemData&, const Pokemon& p, const ItemUseContext&) const {
        return !p.isFainted() && p.hp() < p.maxHp();
    }
    bool applicable(const CureStatusEffect& e, const ItemData&, const Pokemon& p, const ItemUseContext&) const {
        return !p.isFainted() && cures(e.status, p.status());
    }
    bool applicable(const ReviveEffect&, const ItemData&, const Pokemon& p, const ItemUseContext&) const {
        return p.isFainted() && !p.isEgg();
    }
    bool applicable(const RestorePpEffect& e, const ItemData&, const Pokemon& p, const ItemUseContext& c) const {
        if (p.isFainted()) return false;
        if (e.allMoves)
            return std::any_of(p.moves().begin(), p.moves().end(),
                               [](const MoveSlot& s) { return s.pp < s.maxPp; });
        return c.moveSlot && *c.moveSlot < p.moves().size() &&
               p.moves()[*c.moveSlot].pp < p.moves()[*c.moveSlot].maxPp;
    }
    bool applicable(const GainLevelsEffect&, const ItemData&, const Pokemon& p, const ItemUseContext&) const {
        return !p.isFainted() && p.level() < p.maxLevel();
    }
    bool applicable(const CatchEffect&, const ItemData&, const Pokemon&, const ItemUseContext&) const {
        return false;
    }
    bool applicable(const TeachMoveEffect& e, const ItemData& item, const Pokemon& p, const ItemUseContext& c) const {
        const bool machine = item.category == ItemCategory::Machine || item.category == ItemCategory::HiddenMachine;
        if (machine && !p.canLearnByMachine(e.moveId)) return false;
        if (p.knowsMove(e.moveId)) return false;
        if (p.hasFreeMoveSlot()) return true;
        return c.replaceMoveSlot && *c.replaceMoveSlot < p.moves().size() && p.canForgetMove(*c.replaceMoveSlot);
    }
    bool applicable(const AddEvEffect& e, const ItemData&, const Pokemon& p, const ItemUseContext&) const {
        const GameConfig& config = data_.gameConfig();
        return p.ev(e.stat) < e.limit && p.totalEvs() < config.maxEvTotal;
    }
    bool applicable(const RaisePpEffect& e, const ItemData&, const Pokemon& p, const ItemUseContext& c) const {
        return c.moveSlot && *c.moveSlot < p.moves().size() && p.moves()[*c.moveSlot].ppUps < e.maxUps;
    }
    bool applicable(const EvolveEffect&, const ItemData& item, const Pokemon& p, const ItemUseContext&) const {
        return p.itemEvolution(item.id).has_value();
    }

    void apply(const HealHpEffect& e, const ItemData&, Pokemon& p, const ItemUseContext&, ItemUseResult& r) const {
        const int restored = p.heal(e.full ? p.maxHp() : e.amount);
        r.messages.push_back(loc_.text("message.item.hp_restored",
                                       {{"pokemon", nameOf(p)}, {"amount", std::to_string(restored)}}));
    }
    void apply(const CureStatusEffect&, const ItemData&, Pokemon& p, const ItemUseContext&, ItemUseResult& r) const {
        const std::string status = loc_.text("status." + std::string(statusId(p.status())));
        p.clearStatus();
        r.messages.push_back(loc_.text("message.item.status_cured", {{"pokemon", nameOf(p)}, {"status", status}}));
    }
    void apply(const ReviveEffect& e, const ItemData&, Pokemon& p, const ItemUseContext&, ItemUseResult& r) const {
        p.revive(std::max(1, p.maxHp() * e.percentOfMaxHp / 100));
        r.messages.push_back(loc_.text("message.item.revived", {{"pokemon", nameOf(p)}}));
    }
    void apply(const RestorePpEffect& e, const ItemData&, Pokemon& p, const ItemUseContext& c, ItemUseResult& r) const {
        if (e.allMoves) {
            for (std::size_t i = 0; i < p.moves().size(); ++i) p.restorePp(i, e.amount);
            r.messages.push_back(loc_.text("message.item.pp_restored_all", {{"pokemon", nameOf(p)}}));
            return;
        }
        const std::string move = loc_.text("move." + p.moves()[*c.moveSlot].moveId);
        const int restored = p.restorePp(*c.moveSlot, e.amount);
        r.messages.push_back(loc_.text("message.item.pp_restored", {{"move", move}, {"amount", std::to_string(restored)}}));
    }
    void apply(const GainLevelsEffect& e, const ItemData&, Pokemon& p, const ItemUseContext&, ItemUseResult& r) const {
        const GrowthRate& growth = data_.growthRate(p.species().growthRateId);
        const int target = std::min(p.level() + e.levels, p.maxLevel());
        LevelUpResult up = p.gainExperience(growth.expForLevel(target) - p.experience());
        r.messages.push_back(loc_.text("message.item.level_up", {{"pokemon", nameOf(p)}, {"level", std::to_string(up.newLevel)}}));
        for (const auto& move : up.learnedMoves)
            r.messages.push_back(loc_.text("message.item.move_learned", {{"pokemon", nameOf(p)}, {"move", loc_.text("move." + move)}}));
        for (const auto& move : up.pendingMoves)
            r.messages.push_back(loc_.text("message.item.wants_to_learn", {{"pokemon", nameOf(p)}, {"move", loc_.text("move." + move)}}));
        r.levelUp = std::move(up);
    }
    void apply(const CatchEffect&, const ItemData&, Pokemon&, const ItemUseContext&, ItemUseResult&) const {}
    void apply(const TeachMoveEffect& e, const ItemData&, Pokemon& p, const ItemUseContext& c, ItemUseResult& r) const {
        if (p.hasFreeMoveSlot())
            p.learnMove(e.moveId);
        else
            p.replaceMove(*c.replaceMoveSlot, e.moveId);
        r.messages.push_back(loc_.text("message.item.move_learned", {{"pokemon", nameOf(p)}, {"move", loc_.text("move." + e.moveId)}}));
    }
    void apply(const AddEvEffect& e, const ItemData&, Pokemon& p, const ItemUseContext&, ItemUseResult& r) const {
        const int gained = p.addEv(e.stat, std::min(e.amount, e.limit - p.ev(e.stat)));
        r.messages.push_back(loc_.text("message.item.ev_gained", {{"pokemon", nameOf(p)},
                                                                  {"stat", loc_.text("stat." + std::string(statId(e.stat)))},
                                                                  {"amount", std::to_string(gained)}}));
    }
    void apply(const RaisePpEffect& e, const ItemData&, Pokemon& p, const ItemUseContext& c, ItemUseResult& r) const {
        const std::string move = loc_.text("move." + p.moves()[*c.moveSlot].moveId);
        p.raiseMaxPp(*c.moveSlot, e.maxUps, e.percentPerUp);
        r.messages.push_back(loc_.text("message.item.pp_raised", {{"move", move}}));
    }
    void apply(const EvolveEffect&, const ItemData& item, Pokemon& p, const ItemUseContext&, ItemUseResult& r) const {
        const std::string before = nameOf(p);
        const std::string target = *p.itemEvolution(item.id);
        p.evolveTo(target);
        r.messages.push_back(loc_.text("message.item.evolved", {{"pokemon", before}, {"species", loc_.text("species." + target)}}));
        r.evolvedInto = target;
    }

    const IDataRepository& data_;
    const ILocalizationService& loc_;
    std::function<IEventService&()> events_;
};

}
}

std::unique_ptr<IItemService> createItemService(const IDataRepository& data,
                                                const ILocalizationService& localization,
                                                std::function<IEventService&()> events) {
    return std::make_unique<impl::ItemService>(data, localization, std::move(events));
}

}
