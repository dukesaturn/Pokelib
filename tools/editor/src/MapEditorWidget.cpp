#include "MapEditorWidget.hpp"

#include <algorithm>

#include <QApplication>
#include <QLabel>
#include <QDrag>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QKeyEvent>
#include <QListWidget>
#include <QMessageBox>
#include <QMimeData>
#include <QPainter>
#include <QPushButton>
#include <QScrollArea>
#include <QSlider>
#include <QSplitter>
#include <QVBoxLayout>

#include "QtCompat.hpp"
#include "QtOwnership.hpp"

namespace pokelib::editor {

namespace {

constexpr const char* kMime = "application/x-pokelib-placement";

QColor placementColor(PlacementKind kind) {
    switch (kind) {
        case PlacementKind::Building: return QColor(190, 80, 70, 200);
        case PlacementKind::Exit: return QColor(240, 200, 60, 220);
        case PlacementKind::Trainer: return QColor(160, 90, 200, 220);
        case PlacementKind::Event: return QColor(60, 180, 190, 220);
        case PlacementKind::Talker: return QColor(80, 170, 90, 220);
        case PlacementKind::Pickup: return QColor(230, 140, 40, 220);
    }
    return Qt::gray;
}

QString encode(PlacementKind kind, const QString& id) {
    return QString::number(static_cast<int>(kind)) + ":" + id;
}

class SourceList : public QListWidget {
public:
    using QListWidget::QListWidget;

protected:
    QMimeData* mimeData(const QList<QListWidgetItem*>& items) const override {
        if (items.isEmpty()) return nullptr;
        auto& mime = adopt<QMimeData>();
        mime.setData(kMime, items.front()->data(Qt::UserRole).toString().toUtf8());
        return &mime;
    }
};

}

MapCanvas::MapCanvas(MapDocument& map, const WorldCatalog& catalog, QWidget* parent)
    : QWidget(parent), map_(map), catalog_(catalog) {
    setAcceptDrops(true);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    refresh();
}

void MapCanvas::refresh() {
    setFixedSize(map_.width() * cell_ + 1, map_.height() * cell_ + 1);
    update();
}

void MapCanvas::setZoom(int cell) {
    cell_ = std::clamp(cell, 8, 48);
    refresh();
}

void MapCanvas::setSelected(std::optional<std::size_t> index) {
    selected_ = index;
    update();
    emit selectionChanged();
}

QPoint MapCanvas::cellAt(const QPoint& pixel) const { return {pixel.x() / cell_, pixel.y() / cell_}; }

QColor MapCanvas::colorFor(char symbol) const {
    const auto tile = catalog_.tileBySymbol(symbol);
    return tile ? kindColor(tile->kind) : QColor(255, 0, 255);
}

void MapCanvas::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    for (int y = 0; y < map_.height(); ++y)
        for (int x = 0; x < map_.width(); ++x) {
            const char symbol = map_.tileAt(x, y);
            const QRect rect(x * cell_, y * cell_, cell_, cell_);
            painter.fillRect(rect, colorFor(symbol));
            painter.setPen(QColor(0, 0, 0, 50));
            painter.drawRect(rect);
            if (cell_ >= 16) {
                painter.setPen(QColor(0, 0, 0, 140));
                painter.drawText(rect, Qt::AlignCenter, QString(QChar(symbol)));
            }
        }

    const auto& placements = map_.placements();
    for (std::size_t i = 0; i < placements.size(); ++i) {
        const Placement& placement = placements[i];
        int w = 1;
        int h = 1;
        if (placement.kind == PlacementKind::Building) {
            const auto building = catalog_.building(placement.buildingId());
            if (building) {
                w = building->width;
                h = building->height;
            }
        }
        const QRect rect(placement.x() * cell_, placement.y() * cell_, w * cell_, h * cell_);
        painter.fillRect(rect, placementColor(placement.kind));
        if (placement.kind == PlacementKind::Building)
            if (const auto building = catalog_.building(placement.buildingId()))
                for (std::size_t fy = 0; fy < building->facade.size(); ++fy)
                    for (std::size_t fx = 0; fx < building->facade[fy].size(); ++fx)
                        painter.fillRect(QRect((placement.x() + static_cast<int>(fx)) * cell_,
                                               (placement.y() + static_cast<int>(fy)) * cell_, cell_, cell_),
                                         colorFor(building->facade[fy][fx]));
        painter.setPen(QPen(selected_ == i ? Qt::white : Qt::black, selected_ == i ? 3 : 1));
        painter.drawRect(rect.adjusted(1, 1, -1, -1));
        painter.setPen(Qt::white);
        painter.drawText(rect.adjusted(3, 2, -3, -2), Qt::AlignLeft | Qt::AlignTop | Qt::TextWordWrap,
                         QString::fromStdString(placement.label()));
        if (placement.kind == PlacementKind::Building) {
            if (const auto building = catalog_.building(placement.buildingId())) {
                const QRect door((placement.x() + building->doorX) * cell_, (placement.y() + building->doorY) * cell_,
                                 cell_, cell_);
                painter.fillRect(door, QColor(40, 30, 20));
            }
        }
    }

    if (hoverValid_ && dragging_) {
        painter.setPen(QPen(Qt::white, 2, Qt::DashLine));
        painter.drawRect(hover_.x() * cell_, hover_.y() * cell_, cell_, cell_);
    }
}

void MapCanvas::paintAt(const QPoint& cell) {
    if (!map_.inBounds(cell.x(), cell.y()) || map_.tileAt(cell.x(), cell.y()) == brush_) return;
    map_.setTile(cell.x(), cell.y(), brush_);
    update();
    emit changed();
}

void MapCanvas::mousePressEvent(QMouseEvent* event) {
    if (event->button() != Qt::LeftButton) return;
    const QPoint cell = cellAt(positionOf(*event));
    if (!map_.inBounds(cell.x(), cell.y())) return;
    const auto hit = map_.placementAt(catalog_, cell.x(), cell.y());
    if (tool_ == Tool::Paint && !hit) {
        painting_ = true;
        paintAt(cell);
        return;
    }
    setSelected(hit);
    if (hit) {
        dragging_ = hit;
        dragOffset_ = QPoint(cell.x() - map_.placements()[*hit].x(), cell.y() - map_.placements()[*hit].y());
    }
}

void MapCanvas::mouseMoveEvent(QMouseEvent* event) {
    const QPoint cell = cellAt(positionOf(*event));
    if (painting_) {
        paintAt(cell);
        return;
    }
    if (dragging_ && (event->buttons() & Qt::LeftButton)) {
        hover_ = QPoint(cell.x() - dragOffset_.x(), cell.y() - dragOffset_.y());
        hoverValid_ = true;
        update();
    }
}

void MapCanvas::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() != Qt::LeftButton) return;
    painting_ = false;
    if (dragging_ && hoverValid_) {
        if (map_.move(catalog_, *dragging_, hover_.x(), hover_.y())) emit changed();
        else QApplication::beep();
    }
    dragging_.reset();
    hoverValid_ = false;
    update();
}

std::optional<Placement> MapCanvas::placementFromMime(const QMimeData& mime, const QPoint& cell) const {
    if (!mime.hasFormat(kMime)) return std::nullopt;
    const QString text = QString::fromUtf8(mime.data(kMime));
    const int colon = text.indexOf(':');
    if (colon < 0) return std::nullopt;
    const auto kind = static_cast<PlacementKind>(text.left(colon).toInt());
    const std::string id = text.mid(colon + 1).toStdString();
    switch (kind) {
        case PlacementKind::Building: return makeBuilding(id, cell.x(), cell.y());
        case PlacementKind::Trainer: return makeTrainer(id, cell.x(), cell.y());
        case PlacementKind::Exit: return makeExit(id, cell.x(), cell.y());
        case PlacementKind::Event: return makeEvent(id, cell.x(), cell.y());
        case PlacementKind::Talker: return makeTalker(id, "talk." + id, cell.x(), cell.y());
        case PlacementKind::Pickup: return std::nullopt;
    }
    return std::nullopt;
}

void MapCanvas::dragEnterEvent(QDragEnterEvent* event) {
    if (event->mimeData()->hasFormat(kMime)) event->acceptProposedAction();
}

void MapCanvas::dragMoveEvent(QDragMoveEvent* event) {
    hover_ = cellAt(positionOf(*event));
    hoverValid_ = true;
    event->acceptProposedAction();
    update();
}

void MapCanvas::dragLeaveEvent(QDragLeaveEvent*) {
    hoverValid_ = false;
    update();
}

bool MapCanvas::dropMime(const QMimeData& mime, const QPoint& cell) {
    const auto placement = placementFromMime(mime, cell);
    if (!placement) return false;
    const auto index = map_.place(catalog_, *placement);
    if (!index) {
        QApplication::beep();
        update();
        return false;
    }
    setSelected(index);
    emit changed();
    return true;
}

void MapCanvas::dropEvent(QDropEvent* event) {
    hoverValid_ = false;
    if (dropMime(*event->mimeData(), cellAt(positionOf(*event)))) event->acceptProposedAction();
}

MapEditorWidget::MapEditorWidget(MapDocument map, WorldCatalog catalog, Lookups lookups, QWidget* parent)
    : DocumentWidget(parent), map_(std::move(map)), catalog_(std::move(catalog)), lookups_(std::move(lookups)),
      canvas_(adopt<MapCanvas>(map_, catalog_)) {
    auto& root = adopt<QHBoxLayout>(this);
    root.setContentsMargins(0, 0, 0, 0);

    auto& palette = adopt<QWidget>();
    auto& paletteLayout = adopt<QVBoxLayout>(&palette);
    palette.setMaximumWidth(240);

    auto& tiles = adopt<QListWidget>();
    for (const auto& tile : catalog_.tiles) {
        auto& item = adopt<QListWidgetItem>(
            QString("%1  %2 (%3)").arg(QChar(tile.symbol), QString::fromStdString(tile.id), QString::fromStdString(tile.kind)),
            &tiles);
        item.setData(Qt::UserRole, static_cast<int>(tile.symbol));
        item.setBackground(kindColor(tile.kind));
    }
    tiles.setMinimumHeight(190);
    tiles.setMaximumHeight(220);
    paletteLayout.addWidget(&adopt<QLabel>("Tiles: click, then paint on the grid"));
    paletteLayout.addWidget(&tiles);
    connect(&tiles, &QListWidget::currentItemChanged, this, [this](QListWidgetItem* item) {
        if (!item) return;
        canvas_.setBrush(static_cast<char>(item->data(Qt::UserRole).toInt()));
        canvas_.setTool(MapCanvas::Tool::Paint);
    });
    if (tiles.count() > 0) tiles.setCurrentRow(0);

    auto makeSource = [&](const QString& title, PlacementKind kind, const std::vector<std::string>& ids) {
        auto& list = adopt<SourceList>();
        for (const auto& id : ids) {
            auto& item = adopt<QListWidgetItem>(QString::fromStdString(id), &list);
            item.setData(Qt::UserRole, encode(kind, QString::fromStdString(id)));
        }
        list.setDragEnabled(true);
        list.setDragDropMode(QAbstractItemView::DragOnly);
        paletteLayout.addWidget(&adopt<QLabel>(title));
        paletteLayout.addWidget(&list);
        return &list;
    };

    std::vector<std::string> buildingIds;
    for (const auto& b : catalog_.buildings) buildingIds.push_back(b.id);
    std::vector<std::string> sources[] = {buildingIds, catalog_.trainerIds, catalog_.mapIds};
    QListWidget* lists[] = {
        makeSource("Buildings (drag onto the map)", PlacementKind::Building, sources[0]),
        makeSource("Trainers", PlacementKind::Trainer, sources[1]),
        makeSource("Exits to map", PlacementKind::Exit, sources[2]),
    };
    for (QListWidget* list : lists) list->setSelectionMode(QAbstractItemView::SingleSelection);
    auto& eventButton = adopt<QPushButton>("Add event marker...");
    paletteLayout.addWidget(&eventButton);
    connect(&eventButton, &QPushButton::clicked, this, [this] {
        bool ok = false;
        const QString id = QInputDialog::getText(this, "Event", "Event id:", QLineEdit::Normal, {}, &ok).trimmed();
        if (!ok || id.isEmpty()) return;
        const auto index = map_.place(catalog_, makeEvent(id.toStdString(), 0, 0));
        if (!index) {
            QMessageBox::information(this, "Event", "Cell (0, 0) is not free: move what is there first.");
            return;
        }
        canvas_.setSelected(index);
        touch();
    });
    auto& talkerButton = adopt<QPushButton>("Add talking person...");
    paletteLayout.addWidget(&talkerButton);
    connect(&talkerButton, &QPushButton::clicked, this, [this] {
        bool ok = false;
        const QString id = QInputDialog::getText(this, "Talking person", "Id:", QLineEdit::Normal, {}, &ok).trimmed();
        if (!ok || id.isEmpty()) return;
        const std::string textKey = "talk." + map_.id() + "." + id.toStdString();
        const auto index = map_.place(catalog_, makeTalker(id.toStdString(), textKey, 0, 0));
        if (!index) {
            QMessageBox::information(this, "Talking person", "Cell (0, 0) is not free: move what is there first.");
            return;
        }
        canvas_.setSelected(index);
        touch();
    });
    auto& pickupButton = adopt<QPushButton>("Add item on the ground...");
    paletteLayout.addWidget(&pickupButton);
    connect(&pickupButton, &QPushButton::clicked, this, [this] {
        QStringList items;
        for (const auto& item : catalog_.itemIds) items << QString::fromStdString(item);
        if (items.isEmpty()) return;
        bool ok = false;
        const QString item = QInputDialog::getItem(this, "Item on the ground", "Item:", items, 0, false, &ok);
        if (!ok) return;
        const std::string id = item.toStdString() + "_" + std::to_string(map_.placements().size() + 1);
        const auto index = map_.place(catalog_, makePickup(id, item.toStdString(), 0, 0));
        if (!index) {
            QMessageBox::information(this, "Item on the ground", "Cell (0, 0) is not free: move what is there first.");
            return;
        }
        canvas_.setSelected(index);
        touch();
    });
    paletteLayout.addStretch();

    root.addWidget(&palette);

    auto& center = adopt<QVBoxLayout>();
    auto& bar = adopt<QHBoxLayout>();
    auto& sizeButton = adopt<QPushButton>("Map size...");
    auto& editButton = adopt<QPushButton>("Edit selected...");
    auto& removeButton = adopt<QPushButton>("Remove selected");
    auto& zoom = adopt<QSlider>(Qt::Horizontal);
    zoom.setRange(8, 48);
    zoom.setValue(canvas_.zoom());
    zoom.setMaximumWidth(160);
    bar.addWidget(&sizeButton);
    bar.addWidget(&editButton);
    bar.addWidget(&removeButton);
    bar.addWidget(&adopt<QLabel>("Zoom"));
    bar.addWidget(&zoom);
    bar.addStretch();
    center.addLayout(&bar);

    auto& scroll = adopt<QScrollArea>();
    scroll.setWidget(&canvas_);
    scroll.setAlignment(Qt::AlignTop | Qt::AlignLeft);
    center.addWidget(&scroll);
    root.addLayout(&center, 1);

    connect(&sizeButton, &QPushButton::clicked, this, &MapEditorWidget::resizeMap);
    connect(&editButton, &QPushButton::clicked, this, &MapEditorWidget::editSelected);
    connect(&removeButton, &QPushButton::clicked, this, &MapEditorWidget::removeSelected);
    connect(&zoom, &QSlider::valueChanged, &canvas_, &MapCanvas::setZoom);
    connect(&canvas_, &MapCanvas::changed, this, &MapEditorWidget::touch);
}

void MapEditorWidget::touch() {
    modified_ = true;
    canvas_.update();
    emit modifiedChanged();
}

void MapEditorWidget::markSaved() {
    modified_ = false;
    emit modifiedChanged();
}

void MapEditorWidget::resizeMap() {
    bool ok = false;
    const int width = QInputDialog::getInt(this, "Map size", "Width:", map_.width(), 1, 512, 1, &ok);
    if (!ok) return;
    const int height = QInputDialog::getInt(this, "Map size", "Height:", map_.height(), 1, 512, 1, &ok);
    if (!ok) return;
    const auto removed = map_.resize(catalog_, width, height, catalog_.firstWalkableSymbol());
    canvas_.setSelected(std::nullopt);
    canvas_.refresh();
    touch();
    if (removed > 0)
        QMessageBox::information(this, "Map size", QString("%1 placement(s) no longer fit and were removed.").arg(removed));
}

void MapEditorWidget::editSelected() {
    const auto index = canvas_.selected();
    if (!index) return;
    const Placement& placement = map_.placements()[*index];
    PropertiesDialog dialog(QString::fromStdString(placement.label()), placement.kind, placement.fields, lookups_, this);
    if (dialog.exec() != QDialog::Accepted) return;
    map_.setFields(*index, dialog.fields());
    touch();
}

void MapEditorWidget::removeSelected() {
    const auto index = canvas_.selected();
    if (!index) return;
    canvas_.setSelected(std::nullopt);
    map_.remove(*index);
    touch();
}

}
