#pragma once
#include "screens.h"

// Three labels, so the red focus letter stays in the centre.
class WordDisplay : public QWidget {
    QLabel *left, *pivot, *right;
public:
    WordDisplay() {
        auto* row = new QHBoxLayout(this);
        row->setContentsMargins(0, 0, 0, 0);
        row->setSpacing(0);
        left = new QLabel;  pivot = new QLabel;  right = new QLabel;
        left->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        pivot->setAlignment(Qt::AlignCenter);
        right->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        row->addWidget(left, 1);
        row->addWidget(pivot);
        row->addWidget(right, 1);
        setFontSize(56);
    }

    void setFontSize(int size) {
        QFont f;
        f.setPointSize(int(size / 1.6));
        f.setBold(true);
        for (auto* l : {left, pivot, right}) l->setFont(f);
        pivot->setFixedWidth(QFontMetrics(f).horizontalAdvance('W'));
    }

    void setWord(const QString& w) {
        const int n = w.size();
        const int i = n <= 1 ? 0 : n <= 5 ? 1 : n <= 9 ? 2 : n <= 13 ? 3 : 4;
        left->setText(w.left(i));
        pivot->setText(w.mid(i, 1));
        pivot->setStyleSheet("color: #E8102B;");
        right->setText(w.mid(i + 1));
    }

protected:
    void paintEvent(QPaintEvent*) override {   // the two guide ticks
        QPainter p(this);
        p.setPen(QPen(palette().mid().color(), 2));
        const int x = width() / 2;
        p.drawLine(x, 0, x, 14);
        p.drawLine(x, height() - 14, x, height());
    }
};

class ReaderScreen : public Screen {
public:
    WordDisplay* word = new WordDisplay;
    QLabel* hud = label("setat 300   -   carte 0   -   ochi 0   =   300 WPM");
    QLabel* position = label("0 / 1");
    QProgressBar* progress = new QProgressBar;
    QPushButton* back10 = button(QStringLiteral("\u00AB 10"), "ghost");
    QPushButton* play = button("START");
    QPushButton* fwd10 = button(QStringLiteral("10 \u00BB"), "ghost");

    explicit ReaderScreen(std::function<void()> onBack) : Screen("LECTURA", onBack) {
        progress->setRange(0, 1000);
        progress->setTextVisible(false);
        word->setWord("FlashReader");

        body->addWidget(hud);
        body->addWidget(word, 1);
        body->addWidget(progress);
        body->addWidget(position);
        auto* row = new QHBoxLayout;
        row->addWidget(back10);
        row->addWidget(play, 2);
        row->addWidget(fwd10);
        body->addLayout(row);

        QObject::connect(play, &QPushButton::clicked, [this] { select(); });
        // TODO (you): connect back10 and fwd10 to skip words
    }

    void select() override {
        // TODO (you): start/stop a QTimer; this only swaps the text
        play->setText(play->text() == "START" ? "PAUZA" : "START");
    }
    #pragma once
#include "screens.h"

// Three labels, so the red focus letter stays in the centre.
class WordDisplay : public QWidget {
    QLabel *left, *pivot, *right;
public:
    WordDisplay() {
        auto* row = new QHBoxLayout(this);
        row->setContentsMargins(0, 0, 0, 0);
        row->setSpacing(0);
        left = new QLabel;  pivot = new QLabel;  right = new QLabel;
        left->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        pivot->setAlignment(Qt::AlignCenter);
        right->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        row->addWidget(left, 1);
        row->addWidget(pivot);
        row->addWidget(right, 1);
        setFontSize(56);
    }

    void setFontSize(int size) {
        QFont f;
        f.setPointSize(int(size / 1.6));
        f.setBold(true);
        for (auto* l : {left, pivot, right}) l->setFont(f);
        pivot->setFixedWidth(QFontMetrics(f).horizontalAdvance('W'));
    }

    void setWord(const QString& w) {
        const int n = w.size();
        const int i = n <= 1 ? 0 : n <= 5 ? 1 : n <= 9 ? 2 : n <= 13 ? 3 : 4;
        left->setText(w.left(i));
        pivot->setText(w.mid(i, 1));
        pivot->setStyleSheet("color: #E8102B;");
        right->setText(w.mid(i + 1));
    }

protected:
    void paintEvent(QPaintEvent*) override {   // the two guide ticks
        QPainter p(this);
        p.setPen(QPen(palette().mid().color(), 2));
        const int x = width() / 2;
        p.drawLine(x, 0, x, 14);
        p.drawLine(x, height() - 14, x, height());
    }
};

class ReaderScreen : public Screen {
public:
    WordDisplay* word = new WordDisplay;
    QLabel* hud = label("setat 300   -   carte 0   -   ochi 0   =   300 WPM");
    QLabel* position = label("0 / 1");
    QProgressBar* progress = new QProgressBar;
    QPushButton* back10 = button(QStringLiteral("\u00AB 10"), "ghost");
    QPushButton* play = button("START");
    QPushButton* fwd10 = button(QStringLiteral("10 \u00BB"), "ghost");

    explicit ReaderScreen(std::function<void()> onBack) : Screen("LECTURA", onBack) {
        progress->setRange(0, 1000);
        progress->setTextVisible(false);
        word->setWord("FlashReader");

        body->addWidget(hud);
        body->addWidget(word, 1);
        body->addWidget(progress);
        body->addWidget(position);
        auto* row = new QHBoxLayout;
        row->addWidget(back10);
        row->addWidget(play, 2);
        row->addWidget(fwd10);
        body->addLayout(row);

        QObject::connect(play, &QPushButton::clicked, [this] { select(); });
        // TODO (you): connect back10 and fwd10 to skip words
    }

    void select() override {
        // TODO (you): start/stop a QTimer; this only swaps the text
        play->setText(play->text() == "START" ? "PAUZA" : "START");
    }
    void rotate(int) override {
        // TODO (you): change WPM, or step back through the text
    }
};

};
