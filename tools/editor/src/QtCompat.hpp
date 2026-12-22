#pragma once

#include <QColor>
#include <QDropEvent>
#include <QMouseEvent>
#include <QPoint>
#include <QtGlobal>

#include <string>

namespace pokelib::editor {

inline QColor kindColor(const std::string& kind) {
    if (kind == "walkable") return QColor(150, 200, 120);
    if (kind == "blocked") return QColor(70, 90, 60);
    if (kind == "water") return QColor(70, 130, 220);
    if (kind == "air") return QColor(190, 210, 235);
    if (kind == "breakable") return QColor(190, 140, 80);
    return QColor(200, 200, 200);
}

inline QPoint positionOf(const QMouseEvent& event) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return event.position().toPoint();
#else
    return event.pos();
#endif
}

inline QPoint positionOf(const QDropEvent& event) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return event.position().toPoint();
#else
    return event.pos();
#endif
}

}
