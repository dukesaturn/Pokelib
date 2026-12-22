#include "MainWindow.hpp"

#include <QCloseEvent>
#include <QFileDialog>
#include <QMenuBar>
#include <QMessageBox>
#include <QSplitter>
#include <QStatusBar>

#include "Categories.hpp"
#include "EntityPage.hpp"
#include "QtOwnership.hpp"
#include "SettingsPage.hpp"
#include "TextsPage.hpp"

namespace pokelib::editor {

namespace {

QString q(const std::string& text) { return QString::fromStdString(text); }

}

MainWindow::MainWindow() : sidebar_(adopt<QListWidget>()), stack_(adopt<QStackedWidget>()), output_(adopt<QPlainTextEdit>()) {
    setWindowTitle("Pokélib Data Editor");
    resize(1400, 900);
    sidebar_.setMaximumWidth(210);
    sidebar_.setMinimumWidth(170);
    output_.setReadOnly(true);
    output_.setMaximumBlockCount(500);

    auto& right = adopt<QSplitter>(Qt::Vertical);
    right.addWidget(&stack_);
    right.addWidget(&output_);
    right.setStretchFactor(0, 6);
    right.setStretchFactor(1, 1);
    auto& split = adopt<QSplitter>();
    split.addWidget(&sidebar_);
    split.addWidget(&right);
    split.setStretchFactor(1, 1);
    right.setSizes({760, 110});
    right.setChildrenCollapsible(false);
    split.setSizes({200, 1200});
    setCentralWidget(&split);

    auto* fileMenu = menuBar()->addMenu("&File");
    fileMenu->addAction("&Open data folder...", QKeySequence::Open, this, &MainWindow::chooseProject);
    fileMenu->addAction("&Save", QKeySequence::Save, this, &MainWindow::saveCurrent);
    fileMenu->addAction("Save &all", QKeySequence("Ctrl+Shift+S"), this, &MainWindow::saveAll);
    fileMenu->addAction("&Reload from disk", this, &MainWindow::reloadAll);
    fileMenu->addSeparator();
    fileMenu->addAction("&Quit", QKeySequence::Quit, this, &QWidget::close);
    auto* edit = menuBar()->addMenu("&Edit");
    edit->addAction("&Undo", QKeySequence::Undo, this, &MainWindow::undoCurrent);
    edit->addAction("&Redo", QKeySequence::Redo, this, &MainWindow::redoCurrent);
    auto* tools = menuBar()->addMenu("&Tools");
    tools->addAction("&Validate data", QKeySequence("F5"), this, &MainWindow::validate);

    connect(&sidebar_, &QListWidget::currentRowChanged, this, &MainWindow::categoryChanged);
    statusBar()->showMessage("Open a data folder to begin");
}

void MainWindow::log(const QString& text) { output_.appendPlainText(text); }

bool MainWindow::confirmLeave() {
    for (const auto& page : pages_)
        if (page.get().isModified()) {
            const auto answer = QMessageBox::question(this, "Unsaved changes", "Some pages have unsaved changes. Save them?",
                                                      QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
            if (answer == QMessageBox::Cancel) return false;
            if (answer == QMessageBox::Save) {
                for (const auto& p : pages_)
                    if (p.get().isModified() && !p.get().save()) return false;
            }
            return true;
        }
    return true;
}

bool MainWindow::openProject(const QString& directory) {
    if (!confirmLeave()) return false;
    std::unique_ptr<EditorContext> context;
    try {
        context = std::make_unique<EditorContext>(directory.toStdString());
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Open", e.what());
        return false;
    }
    const QSignalBlocker blocker(sidebar_);
    while (stack_.count() > 0) {
        QWidget* widget = stack_.widget(0);
        stack_.removeWidget(widget);
        delete widget;
    }
    sidebar_.clear();
    pages_.clear();
    rowToPage_.clear();
    current_ = -1;
    context_ = std::move(context);

    std::string group;
    for (const auto& category : categories()) {
        if (category.group != group) {
            group = category.group;
            auto& header = adopt<QListWidgetItem>(q(group).toUpper(), &sidebar_);
            header.setFlags(Qt::NoItemFlags);
            QFont font = header.font();
            font.setBold(true);
            font.setPointSize(font.pointSize() - 1);
            header.setFont(font);
            rowToPage_.push_back(-1);
        }
        Page* page = nullptr;
        switch (category.kind) {
            case PageKind::Entities:
            case PageKind::Maps: page = &adopt<EntityPage>(*context_, category); break;
            case PageKind::Settings: page = &adopt<SettingsPage>(*context_, category); break;
            case PageKind::Types: page = &adopt<TypesPage>(*context_, category); break;
            case PageKind::Texts: page = &adopt<TextsPage>(*context_); break;
            case PageKind::Raw: page = &adopt<RawPage>(*context_); break;
        }
        connect(page, &Page::modifiedChanged, this, [this] { updateMarkers(); });
        connect(page, &Page::message, this, [this](const QString& text) { log(text); });
        stack_.addWidget(page);
        pages_.push_back(*page);
        sidebar_.addItem(q(category.title));
        rowToPage_.push_back(static_cast<int>(pages_.size()) - 1);
    }
    setWindowTitle("Pokélib Data Editor - " + directory);
    statusBar()->showMessage(q(std::to_string(context_->project.files().size()) + " files"));
    log("Opened " + directory);
    sidebar_.setCurrentRow(1);
    categoryChanged(1);
    return true;
}

void MainWindow::chooseProject() {
    const QString directory = QFileDialog::getExistingDirectory(this, "Data folder");
    if (!directory.isEmpty()) openProject(directory);
}

void MainWindow::categoryChanged(int row) {
    if (row < 0 || row >= static_cast<int>(rowToPage_.size())) return;
    const int page = rowToPage_[static_cast<std::size_t>(row)];
    if (page < 0) return;
    current_ = page;
    stack_.setCurrentIndex(page);
}

void MainWindow::updateMarkers() {
    std::string group;
    int sidebarRow = 0;
    std::size_t pageIndex = 0;
    for (const auto& category : categories()) {
        if (category.group != group) {
            group = category.group;
            ++sidebarRow;
        }
        auto* item = sidebar_.item(sidebarRow);
        if (item && pageIndex < pages_.size()) item->setText(q(category.title) + (pages_[pageIndex].get().isModified() ? " *" : ""));
        ++sidebarRow;
        ++pageIndex;
    }
}

void MainWindow::saveCurrent() {
    if (current_ >= 0) pages_[static_cast<std::size_t>(current_)].get().save();
}

void MainWindow::undoCurrent() {
    if (current_ >= 0) pages_[static_cast<std::size_t>(current_)].get().undo();
}

void MainWindow::redoCurrent() {
    if (current_ >= 0) pages_[static_cast<std::size_t>(current_)].get().redo();
}

void MainWindow::saveAll() {
    for (const auto& page : pages_)
        if (page.get().isModified()) page.get().save();
}

void MainWindow::validate() {
    if (!context_) return;
    saveAll();
    const std::string error = context_->project.validate();
    if (error.empty()) {
        log("Validation OK");
        statusBar()->showMessage("Data is valid", 5000);
    } else {
        log("Validation failed: " + q(error));
        statusBar()->showMessage("Validation failed", 5000);
    }
}

void MainWindow::reloadAll() {
    if (!context_ || !confirmLeave()) return;
    const QString root = q(context_->project.root().string());
    const int row = sidebar_.currentRow();
    context_.reset();
    for (auto& page : pages_) page.get().deleteLater();
    pages_.clear();
    openProject(root);
    sidebar_.setCurrentRow(row);
}

void MainWindow::closeEvent(QCloseEvent* event) {
    if (!confirmLeave()) {
        event->ignore();
        return;
    }
    event->accept();
}

}
