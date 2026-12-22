#pragma once

#include <QListWidget>
#include <QMainWindow>
#include <QPlainTextEdit>
#include <QStackedWidget>

#include <functional>
#include <memory>
#include <vector>

#include "EditorContext.hpp"

namespace pokelib::editor {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow();

    bool openProject(const QString& directory);

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void chooseProject();
    void saveCurrent();
    void undoCurrent();
    void redoCurrent();
    void saveAll();
    void validate();
    void reloadAll();
    void categoryChanged(int row);

private:
    bool confirmLeave();
    void updateMarkers();
    void log(const QString& text);

    std::unique_ptr<EditorContext> context_;
    QListWidget& sidebar_;
    QStackedWidget& stack_;
    QPlainTextEdit& output_;
    std::vector<std::reference_wrapper<Page>> pages_;
    std::vector<int> rowToPage_;
    int current_ = -1;
};

}
