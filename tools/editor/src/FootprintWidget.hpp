#pragma once

#include <QSpinBox>
#include <QWidget>

#include <string>
#include <vector>

#include "MapDocument.hpp"

namespace pokelib::editor {

class FootprintCanvas : public QWidget {
    Q_OBJECT

public:
    enum class Tool { Door, Facade };

    FootprintCanvas(int width, int height, int doorX, int doorY, std::vector<std::string> facade,
                    std::vector<TileInfo> tiles, QWidget* parent = nullptr);

    int footprintWidth() const noexcept { return width_; }
    int footprintHeight() const noexcept { return height_; }
    int doorX() const noexcept { return doorX_; }
    int doorY() const noexcept { return doorY_; }
    const std::vector<std::string>& facade() const noexcept { return facade_; }

    void setSize(int width, int height);
    void setTool(Tool tool) { tool_ = tool; }
    void setBrush(char symbol) { brush_ = symbol; }
    void clearFacade();

signals:
    void changed();

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;

private:
    void applyAt(const QPoint& pixel);
    void ensureFacade();
    char baseSymbol() const;
    QColor colorOf(char symbol) const;

    int width_;
    int height_;
    int doorX_;
    int doorY_;
    std::vector<std::string> facade_;
    std::vector<TileInfo> tiles_;
    Tool tool_ = Tool::Door;
    char brush_ = '.';
};

class FootprintWidget : public QWidget {
    Q_OBJECT

public:
    FootprintWidget(int width, int height, int doorX, int doorY, std::vector<std::string> facade,
                    std::vector<TileInfo> tiles, QWidget* parent = nullptr);

    int footprintWidth() const { return canvas_.footprintWidth(); }
    int footprintHeight() const { return canvas_.footprintHeight(); }
    int doorX() const { return canvas_.doorX(); }
    int doorY() const { return canvas_.doorY(); }
    const std::vector<std::string>& facade() const { return canvas_.facade(); }

signals:
    void changed();

private:
    FootprintCanvas& canvas_;
};

}
