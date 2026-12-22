#include <QApplication>

#include "MainWindow.hpp"

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    pokelib::editor::MainWindow window;
    window.show();
    if (argc > 1) window.openProject(QString::fromLocal8Bit(argv[1]));
    return app.exec();
}
