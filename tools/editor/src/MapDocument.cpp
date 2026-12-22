#include "MapDocument.hpp"

#include <algorithm>
#include <stdexcept>

namespace pokelib::editor {

namespace {

using core::JsonValue;

const JsonValue* findField(const JsonValue::Object& fields, std::string_view key) {
    for (const auto& [name, value] : fields)
        if (name == key) return &value;
    return nullptr;
}

void setField(JsonValue::Object& fields, std::string_view key, JsonValue value) {
    for (auto& [name, existing] : fields)
        if (name == key) {
            existing = std::move(value);
            return;
        }
    fields.emplace_back(std::string(key), std::move(value));
}

int intField(const JsonValue::Object& fields, std::string_view key) {
    const JsonValue* value = findField(fields, key);
    return value && value->isInteger() ? static_cast<int>(value->asInteger()) : 0;
}

std::string stringField(const JsonValue::Object& fields, std::string_view key) {
    const JsonValue* value = findField(fields, key);
    return value && value->isString() ? value->asString() : std::string();
}

constexpr PlacementKind kKinds[] = {PlacementKind::Building, PlacementKind::Exit, PlacementKind::Trainer,
                                    PlacementKind::Event, PlacementKind::Talker, PlacementKind::Pickup};

bool overlaps(int ax0, int ay0, int ax1, int ay1, int bx0, int by0, int bx1, int by1) {
    return ax0 <= bx1 && bx0 <= ax1 && ay0 <= by1 && by0 <= ay1;
}

}

std::optional<TileInfo> WorldCatalog::tileBySymbol(char symbol) const {
    for (const auto& tile : tiles)
        if (tile.symbol == symbol) return tile;
    return std::nullopt;
}

std::optional<BuildingInfo> WorldCatalog::building(std::string_view id) const {
    for (const auto& b : buildings)
        if (b.id == id) return b;
    return std::nullopt;
}

char WorldCatalog::firstWalkableSymbol() const {
    for (const auto& tile : tiles)
        if (tile.kind == "walkable") return tile.symbol;
    return tiles.empty() ? '.' : tiles.front().symbol;
}

std::string_view placementKey(PlacementKind kind) {
    switch (kind) {
        case PlacementKind::Building: return "buildings";
        case PlacementKind::Exit: return "exits";
        case PlacementKind::Trainer: return "trainers";
        case PlacementKind::Event: return "events";
        case PlacementKind::Talker: return "talkers";
        case PlacementKind::Pickup: return "pickups";
    }
    return "buildings";
}

int Placement::x() const { return intField(fields, "x"); }

int Placement::y() const { return intField(fields, "y"); }

void Placement::setPosition(int newX, int newY) {
    setField(fields, "x", JsonValue::integer(newX));
    setField(fields, "y", JsonValue::integer(newY));
}

std::string Placement::buildingId() const { return kind == PlacementKind::Building ? stringField(fields, "building") : std::string(); }

std::string Placement::label() const {
    switch (kind) {
        case PlacementKind::Building: return stringField(fields, "building");
        case PlacementKind::Exit: return "-> " + stringField(fields, "toMap");
        case PlacementKind::Trainer: return stringField(fields, "trainer");
        case PlacementKind::Event: return stringField(fields, "event");
        case PlacementKind::Talker: return stringField(fields, "id");
        case PlacementKind::Pickup: return stringField(fields, "item");
    }
    return {};
}

Placement makeBuilding(std::string_view buildingId, int x, int y) {
    Placement p{PlacementKind::Building, {}};
    setField(p.fields, "building", JsonValue::string(buildingId));
    p.setPosition(x, y);
    return p;
}

Placement makeTrainer(std::string_view trainerId, int x, int y) {
    Placement p{PlacementKind::Trainer, {}};
    setField(p.fields, "trainer", JsonValue::string(trainerId));
    p.setPosition(x, y);
    setField(p.fields, "facing", JsonValue::string("down"));
    setField(p.fields, "sight", JsonValue::integer(3));
    return p;
}

Placement makeExit(std::string_view toMap, int x, int y) {
    Placement p{PlacementKind::Exit, {}};
    p.setPosition(x, y);
    setField(p.fields, "toMap", JsonValue::string(toMap));
    setField(p.fields, "toX", JsonValue::integer(1));
    setField(p.fields, "toY", JsonValue::integer(1));
    return p;
}

Placement makeEvent(std::string_view eventId, int x, int y) {
    Placement p{PlacementKind::Event, {}};
    setField(p.fields, "event", JsonValue::string(eventId));
    p.setPosition(x, y);
    setField(p.fields, "trigger", JsonValue::string("step"));
    return p;
}

Placement makeTalker(std::string_view id, std::string_view textKey, int x, int y) {
    Placement p{PlacementKind::Talker, {}};
    setField(p.fields, "id", JsonValue::string(id));
    setField(p.fields, "text", JsonValue::string(textKey));
    p.setPosition(x, y);
    return p;
}

Placement makePickup(std::string_view id, std::string_view itemId, int x, int y) {
    Placement p{PlacementKind::Pickup, {}};
    setField(p.fields, "id", JsonValue::string(id));
    setField(p.fields, "item", JsonValue::string(itemId));
    setField(p.fields, "quantity", JsonValue::integer(1));
    p.setPosition(x, y);
    return p;
}

MapDocument MapDocument::create(std::string id, int width, int height, char fill) {
    if (width < 1 || height < 1) throw std::invalid_argument("map size must be at least 1x1");
    MapDocument map;
    map.id_ = std::move(id);
    map.nameKey_ = "map.name." + map.id_;
    map.width_ = width;
    map.height_ = height;
    map.rows_.assign(static_cast<std::size_t>(height), std::string(static_cast<std::size_t>(width), fill));
    return map;
}

MapDocument MapDocument::fromJson(const JsonValue& json) {
    if (!json.isObject()) throw std::invalid_argument("a map file must contain an object");
    MapDocument map;
    map.original_ = json.asObject();
    map.id_ = stringField(map.original_, "id");
    map.nameKey_ = stringField(map.original_, "nameKey");
    const JsonValue* rows = findField(map.original_, "rows");
    if (!rows || !rows->isArray()) throw std::invalid_argument("the map has no rows");
    for (const auto& row : rows->asArray()) {
        if (!row.isString()) throw std::invalid_argument("a row must be a string");
        map.rows_.push_back(row.asString());
    }
    map.height_ = static_cast<int>(map.rows_.size());
    map.width_ = map.rows_.empty() ? 0 : static_cast<int>(map.rows_.front().size());
    for (const auto& row : map.rows_)
        if (static_cast<int>(row.size()) != map.width_) throw std::invalid_argument("the rows have different lengths");
    for (PlacementKind kind : kKinds) {
        const JsonValue* list = findField(map.original_, placementKey(kind));
        if (!list || !list->isArray()) continue;
        for (const auto& item : list->asArray()) {
            if (!item.isObject()) throw std::invalid_argument("a placement must be an object");
            map.placements_.push_back(Placement{kind, item.asObject()});
        }
    }
    return map;
}

JsonValue MapDocument::toJson() const {
    JsonValue::Object result = original_;
    setField(result, "id", JsonValue::string(id_));
    setField(result, "nameKey", JsonValue::string(nameKey_));
    setField(result, "width", JsonValue::integer(width_));
    setField(result, "height", JsonValue::integer(height_));
    JsonValue rows = JsonValue::array();
    for (const auto& row : rows_) rows.push(JsonValue::string(row));
    setField(result, "rows", std::move(rows));
    for (PlacementKind kind : kKinds) {
        JsonValue list = JsonValue::array();
        std::size_t count = 0;
        for (const auto& placement : placements_)
            if (placement.kind == kind) {
                JsonValue object = JsonValue::object();
                for (const auto& [key, value] : placement.fields) object.set(key, value);
                list.push(std::move(object));
                ++count;
            }
        const std::string key(placementKey(kind));
        if (count > 0) {
            setField(result, key, std::move(list));
        } else {
            std::erase_if(result, [&](const auto& pair) { return pair.first == key; });
        }
    }
    JsonValue out = JsonValue::object();
    for (auto& [key, value] : result) out.set(key, std::move(value));
    return out;
}

char MapDocument::tileAt(int x, int y) const {
    if (!inBounds(x, y)) throw std::out_of_range("position outside the map");
    return rows_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)];
}

void MapDocument::setTile(int x, int y, char symbol) {
    if (!inBounds(x, y)) throw std::out_of_range("position outside the map");
    rows_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] = symbol;
}

std::optional<MapDocument::Footprint> MapDocument::footprintOf(const WorldCatalog& catalog, const Placement& placement) const {
    if (placement.kind != PlacementKind::Building) return Footprint{placement.x(), placement.y(), placement.x(), placement.y()};
    const auto building = catalog.building(placement.buildingId());
    if (!building) return std::nullopt;
    return Footprint{placement.x(), placement.y(), placement.x() + building->width - 1, placement.y() + building->height - 1};
}

std::size_t MapDocument::resize(const WorldCatalog& catalog, int width, int height, char fill) {
    if (width < 1 || height < 1) throw std::invalid_argument("map size must be at least 1x1");
    std::vector<std::string> rows(static_cast<std::size_t>(height), std::string(static_cast<std::size_t>(width), fill));
    for (int y = 0; y < std::min(height, height_); ++y)
        for (int x = 0; x < std::min(width, width_); ++x)
            rows[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] = rows_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)];
    width_ = width;
    height_ = height;
    rows_ = std::move(rows);
    const std::size_t before = placements_.size();
    std::erase_if(placements_, [&](const Placement& placement) {
        const auto footprint = footprintOf(catalog, placement);
        return !footprint || !inBounds(footprint->x0, footprint->y0) || !inBounds(footprint->x1, footprint->y1);
    });
    return before - placements_.size();
}

bool MapDocument::canPlace(const WorldCatalog& catalog, const Placement& placement, std::optional<std::size_t> ignore) const {
    const auto footprint = footprintOf(catalog, placement);
    if (!footprint || !inBounds(footprint->x0, footprint->y0) || !inBounds(footprint->x1, footprint->y1)) return false;
    for (std::size_t i = 0; i < placements_.size(); ++i) {
        if (ignore && *ignore == i) continue;
        const auto other = footprintOf(catalog, placements_[i]);
        if (!other) continue;
        const bool bothMarkers = placement.kind != PlacementKind::Building && placements_[i].kind != PlacementKind::Building;
        const bool anyBuilding = placement.kind == PlacementKind::Building || placements_[i].kind == PlacementKind::Building;
        if (!bothMarkers && !anyBuilding) continue;
        if (overlaps(footprint->x0, footprint->y0, footprint->x1, footprint->y1, other->x0, other->y0, other->x1, other->y1))
            return false;
    }
    return true;
}

std::optional<std::size_t> MapDocument::place(const WorldCatalog& catalog, Placement placement) {
    if (!canPlace(catalog, placement)) return std::nullopt;
    placements_.push_back(std::move(placement));
    return placements_.size() - 1;
}

bool MapDocument::move(const WorldCatalog& catalog, std::size_t index, int x, int y) {
    if (index >= placements_.size()) throw std::out_of_range("placement index out of range");
    Placement moved = placements_[index];
    moved.setPosition(x, y);
    if (!canPlace(catalog, moved, index)) return false;
    placements_[index] = std::move(moved);
    return true;
}

void MapDocument::remove(std::size_t index) {
    if (index >= placements_.size()) throw std::out_of_range("placement index out of range");
    placements_.erase(placements_.begin() + static_cast<std::ptrdiff_t>(index));
}

void MapDocument::setFields(std::size_t index, JsonValue::Object fields) {
    if (index >= placements_.size()) throw std::out_of_range("placement index out of range");
    placements_[index].fields = std::move(fields);
}

std::optional<std::size_t> MapDocument::placementAt(const WorldCatalog& catalog, int x, int y) const {
    for (std::size_t i = placements_.size(); i-- > 0;) {
        const auto footprint = footprintOf(catalog, placements_[i]);
        if (footprint && x >= footprint->x0 && x <= footprint->x1 && y >= footprint->y0 && y <= footprint->y1) return i;
    }
    return std::nullopt;
}

}
