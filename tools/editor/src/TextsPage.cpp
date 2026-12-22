#include "TextsPage.hpp"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QSplitter>
#include <QVBoxLayout>

#include "JsonConvert.hpp"
#include "QtOwnership.hpp"

namespace pokelib::editor {

namespace {

QString q(const std::string& text) { return QString::fromStdString(text); }

}

TextsPage::TextsPage(EditorContext& context, QWidget* parent)
    : Page(parent), ctx_(context), filter_(adopt<QLineEdit>()), missing_(adopt<QCheckBox>("Only missing translations")),
      table_(adopt<QTableWidget>()) {
    auto& root = adopt<QVBoxLayout>(this);
    auto& header = adopt<QHBoxLayout>();
    auto& title = adopt<QLabel>("Texts and languages  (locales/*.json)");
    QFont font = title.font();
    font.setBold(true);
    font.setPointSize(font.pointSize() + 3);
    title.setFont(font);
    auto& addKeyButton = adopt<QPushButton>("New text");
    auto& addLanguageButton = adopt<QPushButton>("New language");
    auto& saveButton = adopt<QPushButton>("Save");
    header.addWidget(&title, 1);
    header.addWidget(&addKeyButton);
    header.addWidget(&addLanguageButton);
    header.addWidget(&saveButton);
    root.addLayout(&header);
    auto& bar = adopt<QHBoxLayout>();
    filter_.setPlaceholderText("Filter by key or text...");
    bar.addWidget(&filter_, 1);
    bar.addWidget(&missing_);
    root.addLayout(&bar);
    root.addWidget(&table_, 1);
    table_.horizontalHeader()->setStretchLastSection(true);
    connect(&filter_, &QLineEdit::textChanged, this, [this] { fill(); });
    connect(&missing_, &QCheckBox::toggled, this, [this] { fill(); });
    connect(&addKeyButton, &QPushButton::clicked, this, [this] { addKey(); });
    connect(&addLanguageButton, &QPushButton::clicked, this, [this] { addLanguage(); });
    connect(&saveButton, &QPushButton::clicked, this, [this] { save(); });
    connect(&table_, &QTableWidget::cellChanged, this, [this](int row, int column) {
        if (filling_ || column == 0) return;
        const std::string path = table_.item(row, 0)->text().toStdString();
        const std::string language = ctx_.locales.languages()[static_cast<std::size_t>(column - 1)];
        ctx_.locales.setText(language, path, table_.item(row, column)->text().toStdString());
        emit modifiedChanged();
    });
    fill();
}

void TextsPage::fill() {
    filling_ = true;
    const auto& languages = ctx_.locales.languages();
    table_.clear();
    table_.setColumnCount(static_cast<int>(languages.size()) + 1);
    QStringList headers{"Key"};
    for (const auto& l : languages) headers << q(ctx_.locales.languageName(l));
    table_.setHorizontalHeaderLabels(headers);
    const QString needle = filter_.text();
    std::vector<std::string> rows;
    for (const auto& path : ctx_.locales.paths()) {
        bool anyMissing = false;
        bool matches = needle.isEmpty() || q(path).contains(needle, Qt::CaseInsensitive);
        for (const auto& l : languages) {
            const auto text = ctx_.locales.text(l, path);
            if (!text || text->empty()) anyMissing = true;
            if (text && q(*text).contains(needle, Qt::CaseInsensitive)) matches = true;
        }
        if (matches && (!missing_.isChecked() || anyMissing)) rows.push_back(path);
    }
    table_.setRowCount(static_cast<int>(rows.size()));
    for (int r = 0; r < static_cast<int>(rows.size()); ++r) {
        auto& key = adopt<QTableWidgetItem>(q(rows[static_cast<std::size_t>(r)]));
        key.setFlags(key.flags() & ~Qt::ItemIsEditable);
        table_.setItem(r, 0, &key);
        for (int c = 0; c < static_cast<int>(languages.size()); ++c) {
            const auto text = ctx_.locales.text(languages[static_cast<std::size_t>(c)], rows[static_cast<std::size_t>(r)]);
            auto& item = adopt<QTableWidgetItem>(q(text.value_or("")));
            if (!text || text->empty()) item.setBackground(QColor(255, 220, 200));
            table_.setItem(r, c + 1, &item);
        }
    }
    table_.resizeColumnToContents(0);
    filling_ = false;
}

void TextsPage::addKey() {
    bool ok = false;
    const QString path = QInputDialog::getText(this, "New text", "Key (dots separate the levels, e.g. quest.intro):", QLineEdit::Normal, {}, &ok).trimmed();
    if (!ok || path.isEmpty()) return;
    for (const auto& l : ctx_.locales.languages()) ctx_.locales.setText(l, path.toStdString(), "");
    filter_.setText(path);
    fill();
    emit modifiedChanged();
}

void TextsPage::addLanguage() {
    QMessageBox::information(this, "New language",
                             "To add a language, create locales/<code>.json with a \"name\" and an empty \"texts\" object (use the Raw JSON page), then reload. Every key then shows as missing until translated.");
}

bool TextsPage::save() {
    try {
        ctx_.locales.save();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Save", e.what());
        return false;
    }
    emit message("Saved locales");
    emit modifiedChanged();
    return true;
}

void TextsPage::reload() {
    ctx_.locales.reload();
    fill();
    emit modifiedChanged();
}

RawPage::RawPage(EditorContext& context, QWidget* parent)
    : Page(parent), ctx_(context), files_(adopt<QListWidget>()), host_(adopt<QWidget>()) {
    auto& root = adopt<QHBoxLayout>(this);
    auto& split = adopt<QSplitter>();
    root.addWidget(&split);
    auto& left = adopt<QWidget>();
    auto& leftLayout = adopt<QVBoxLayout>(&left);
    leftLayout.setContentsMargins(0, 0, 0, 0);
    auto& filter = adopt<QLineEdit>();
    filter.setPlaceholderText("Filter files...");
    leftLayout.addWidget(&filter);
    leftLayout.addWidget(&files_, 1);
    auto& right = adopt<QWidget>();
    auto& rightLayout = adopt<QVBoxLayout>(&right);
    auto& saveButton = adopt<QPushButton>("Save");
    rightLayout.addWidget(&saveButton);
    auto& hostLayout = adopt<QVBoxLayout>(&host_);
    hostLayout.setContentsMargins(0, 0, 0, 0);
    rightLayout.addWidget(&host_, 1);
    split.addWidget(&left);
    split.addWidget(&right);
    split.setStretchFactor(1, 1);
    connect(&filter, &QLineEdit::textChanged, this, [this](const QString& text) {
        for (int i = 0; i < files_.count(); ++i) files_.item(i)->setHidden(!files_.item(i)->text().contains(text, Qt::CaseInsensitive));
    });
    connect(&files_, &QListWidget::itemActivated, this, [this](QListWidgetItem* item) { open(item->text()); });
    connect(&files_, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) { open(item->text()); });
    connect(&saveButton, &QPushButton::clicked, this, [this] { save(); });
    for (const auto& file : ctx_.project.files()) files_.addItem(q(file));
}

void RawPage::open(const QString& file) {
    if (file.toStdString() == current_) return;
    if (isModified()) {
        const auto answer = QMessageBox::question(this, "Unsaved changes", "Save the open file first?", QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
        if (answer == QMessageBox::Cancel) return;
        if (answer == QMessageBox::Save && !save()) return;
    }
    try {
        auto& editor = adopt<JsonTreeEditor>(ctx_.project.read(file.toStdString()));
        if (editor_) {
            host_.layout()->removeWidget(editor_);
            editor_->deleteLater();
        }
        editor_ = &editor;
        current_ = file.toStdString();
        host_.layout()->addWidget(&editor);
        connect(&editor, &DocumentWidget::modifiedChanged, this, [this] { emit modifiedChanged(); });
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Open", e.what());
    }
}

bool RawPage::save() {
    if (!editor_) return true;
    try {
        ctx_.project.write(current_, editor_->toJson());
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Save", e.what());
        return false;
    }
    editor_->markSaved();
    ctx_.locales.reload();
    ctx_.refresh();
    emit message("Saved " + q(current_));
    return true;
}

void RawPage::reload() {
    files_.clear();
    for (const auto& file : ctx_.project.files()) files_.addItem(q(file));
    if (editor_) {
        editor_->deleteLater();
        editor_ = nullptr;
    }
    current_.clear();
}

}
