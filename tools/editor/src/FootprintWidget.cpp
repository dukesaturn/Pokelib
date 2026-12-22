#include "FootprintWidget.hpp"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>

#include <algorithm>

#include "QtCompat.hpp"
#include "QtOwnership.hpp"

namespace pokelib::editor {

namespace {

constexpr int kCell = 26;

}

FootprintCanvas::FootprintCanvas(int width, int height, int doorX, int doorY, std::vector<std::string> facade,
                                 std::vector<TileInfo> tiles, QWidget* parent)
    : QWidget(parent), width_(width), height_(height), doorX_(doorX), doorY_(doorY), facade_(std::move(facade)),
      tiles_(std::move(tiles)) {
    setFixedSize(width_ * kCell + 1, height_ * kCell + 1);
    setMouseTracking(false);
    if (!tiles_.empty()) brush_ = tiles_.front().symbol;
}

char FootprintCanvas::baseSymbol() const {
    for (const TileInfo& tile : tiles_)
        if (tile.kind == "blocked") return tile.symbol;
    return tiles_.empty() ? '#' : tiles_.front().symbol;
}

QColor FootprintCanvas::colorOf(char symbol) const {
    for (const TileInfo& tile : tiles_)
        if (tile.symbol == symbol) return kindColor(tile.kind);
    return QColor(255, 0, 255);
}

void FootprintCanvas::ensureFacade() {
    if (!facade_.empty()) return;
    facade_.assign(static_cast<std::size_t>(height_), std::string(static_cast<std::size_t>(width_), baseSymbol()));
}

void FootprintCanvas::clearFacade() {
    facade_.clear();
    update();
    emit changed();
}

void FootprintCanvas::setSize(int width, int height) {
    width_ = width;
    height_ = height;
    doorX_ = std::clamp(doorX_, 0, width_ - 1);
    doorY_ = std::clamp(doorY_, 0, height_ - 1);
    if (!facade_.empty()) {
        facade_.resize(static_cast<std::size_t>(height_), std::string(static_cast<std::size_t>(width_), baseSymbol()));
        for (std::string& row : facade_) row.resize(static_cast<std::size_t>(width_), baseSymbol());
    }
    setFixedSize(width_ * kCell + 1, height_ * kCell + 1);
    update();
    emit changed();
}

void FootprintCanvas::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    for (int y = 0; y < height_; ++y)
        for (int x = 0; x < width_; ++x) {
            const QRect rect(x * kCell, y * kCell, kCell, kCell);
            const bool door = x == doorX_ && y == doorY_;
            const bool edge = x == 0 || y == 0 || x == width_ - 1 || y == height_ - 1;
            QColor fill = edge ? QColor(170, 90, 70) : QColor(200, 130, 100);
            const bool painted = !facade_.empty();
            if (painted) fill = colorOf(facade_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)]);
            painter.fillRect(rect, door ? QColor(60, 40, 20) : fill);
            painter.setPen(QColor(0, 0, 0, 70));
            painter.drawRect(rect);
            if (painted && !door) {
                painter.setPen(QColor(0, 0, 0, 140));
                painter.drawText(rect, Qt::AlignCenter,
                                 QString(QChar(facade_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)])));
            }
            if (door) {
                painter.setPen(Qt::white);
                painter.drawText(rect, Qt::AlignCenter, "door");
            }
        }
}

void FootprintCanvas::applyAt(const QPoint& point) {
    const int x = point.x() / kCell;
    const int y = point.y() / kCell;
    if (point.x() < 0 || point.y() < 0 || x >= width_ || y >= height_) return;
    if (tool_ == Tool::Door) {
        if (doorX_ == x && doorY_ == y) return;
        doorX_ = x;
        doorY_ = y;
    } else {
        ensureFacade();
        char& cell = facade_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)];
        if (cell == brush_) return;
        cell = brush_;
    }
    update();
    emit changed();
}

void FootprintCanvas::mousePressEvent(QMouseEvent* event) { applyAt(positionOf(*event)); }

void FootprintCanvas::mouseMoveEvent(QMouseEvent* event) {
    if (tool_ == Tool::Facade && (event->buttons() & Qt::LeftButton)) applyAt(positionOf(*event));
}

FootprintWidget::FootprintWidget(int width, int height, int doorX, int doorY, std::vector<std::string> facade,
                                 std::vector<TileInfo> tiles, QWidget* parent)
    : QWidget(parent), canvas_(adopt<FootprintCanvas>(width, height, doorX, doorY, std::move(facade), tiles)) {
    auto& layout = adopt<QVBoxLayout>(this);
    auto& bar = adopt<QHBoxLayout>();
    auto& w = adopt<QSpinBox>();
    auto& h = adopt<QSpinBox>();
    w.setRange(2, 64);
    h.setRange(2, 64);
    w.setValue(width);
    h.setValue(height);
    bar.addWidget(&adopt<QLabel>("Width"));
    bar.addWidget(&w);
    bar.addWidget(&adopt<QLabel>("Height"));
    bar.addWidget(&h);
    bar.addStretch(1);
    layout.addLayout(&bar);

    auto& tools = adopt<QHBoxLayout>();
    auto& mode = adopt<QComboBox>();
    mode.addItem("Place the door (click a cell)");
    mode.addItem("Paint the facade (drag with a tile)");
    auto& brush = adopt<QComboBox>();
    for (const TileInfo& tile : tiles) {
        brush.addItem(QString::fromStdString(tile.id + " (" + std::string(1, tile.symbol) + ")"), QChar(tile.symbol));
        brush.setItemData(brush.count() - 1, kindColor(tile.kind), Qt::BackgroundRole);
    }
    auto& clear = adopt<QPushButton>("Clear facade");
    tools.addWidget(&adopt<QLabel>("Tool"));
    tools.addWidget(&mode);
    tools.addWidget(&brush);
    tools.addWidget(&clear);
    tools.addStretch(1);
    layout.addLayout(&tools);
    brush.setEnabled(false);
    clear.setEnabled(false);

    auto& scroll = adopt<QScrollArea>();
    scroll.setWidget(&canvas_);
    scroll.setAlignment(Qt::AlignTop | Qt::AlignLeft);
    layout.addWidget(&scroll, 1);
    auto resize = [this, &w, &h] { canvas_.setSize(w.value(), h.value()); };
    connect(&w, &QSpinBox::valueChanged, this, resize);
    connect(&h, &QSpinBox::valueChanged, this, resize);
    connect(&mode, &QComboBox::currentIndexChanged, this, [this, &brush, &clear](int index) {
        canvas_.setTool(index == 0 ? FootprintCanvas::Tool::Door : FootprintCanvas::Tool::Facade);
        brush.setEnabled(index == 1);
        clear.setEnabled(index == 1);
    });
    connect(&brush, &QComboBox::currentIndexChanged, this, [this, &brush](int index) {
        if (index >= 0) canvas_.setBrush(brush.itemData(index).toChar().toLatin1());
    });
    connect(&clear, &QPushButton::clicked, &canvas_, &FootprintCanvas::clearFacade);
    connect(&canvas_, &FootprintCanvas::changed, this, &FootprintWidget::changed);
}

}
