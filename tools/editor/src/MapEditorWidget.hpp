#pragma once

#include <QMimeData>
#include <QWidget>

#include <optional>

#include "DocumentWidget.hpp"
#include "MapDocument.hpp"
#include "PropertiesDialog.hpp"

namespace pokelib::editor {

class MapCanvas : public QWidget {
    Q_OBJECT

public:
    enum class Tool { Paint, Select };

    MapCanvas(MapDocument& map, const WorldCatalog& catalog, QWidget* parent = nullptr);

    void setTool(Tool tool) { tool_ = tool; }
    void setBrush(char symbol) { brush_ = symbol; }
    void setZoom(int cell);
    int zoom() const noexcept { return cell_; }
    void setSelected(std::optional<std::size_t> index);
    std::optional<std::size_t> selected() const noexcept { return selected_; }
    void refresh();
    bool dropMime(const QMimeData& mime, const QPoint& cell);

signals:
    void changed();
    void selectionChanged();

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragMoveEvent(QDragMoveEvent* event) override;
    void dragLeaveEvent(QDragLeaveEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private:
    QPoint cellAt(const QPoint& pixel) const;
    void paintAt(const QPoint& cell);
    QColor colorFor(char symbol) const;
    std::optional<Placement> placementFromMime(const QMimeData& mime, const QPoint& cell) const;

    MapDocument& map_;
    const WorldCatalog& catalog_;
    Tool tool_ = Tool::Paint;
    char brush_ = '.';
    int cell_ = 20;
    std::optional<std::size_t> selected_;
    std::optional<std::size_t> dragging_;
    QPoint dragOffset_;
    QPoint hover_{-1, -1};
    bool hoverValid_ = false;
    bool painting_ = false;
};

class MapEditorWidget : public DocumentWidget {
    Q_OBJECT

public:
    MapEditorWidget(MapDocument map, WorldCatalog catalog, Lookups lookups, QWidget* parent = nullptr);

    core::JsonValue toJson() const override { return map_.toJson(); }
    bool isModified() const override { return modified_; }
    void markSaved() override;

private slots:
    void resizeMap();
    void editSelected();
    void removeSelected();

private:
    void touch();

    MapDocument map_;
    WorldCatalog catalog_;
    Lookups lookups_;
    MapCanvas& canvas_;
    bool modified_ = false;
};

}
