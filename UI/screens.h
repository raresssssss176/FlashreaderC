#pragma once
#include <QtWidgets>
#include <functional>

inline QPushButton* button(const QString& text, const char* style = "") {
    auto* b = new QPushButton(text);
    b->setObjectName(style);
    return b;
}

inline QLabel* label(const QString& text, const char* style = "hint") {
    auto* l = new QLabel(text);
    l->setObjectName(style);
    l->setAlignment(Qt::AlignCenter);
    return l;
}

// Base screen: margins, plus an optional nav bar with a back arrow.
class Screen : public QWidget {
public:
    QVBoxLayout* body;
    QLabel* title = nullptr;

    Screen(const QString& name, std::function<void()> onBack) {
        body = new QVBoxLayout(this);
        body->setContentsMargins(18, 14, 18, 10);
        body->setSpacing(10);
        if (name.isEmpty()) return;

        auto* bar = new QHBoxLayout;
        auto* back = button(QStringLiteral("\u2190"), "flat");
        back->setFixedWidth(60);
        QObject::connect(back, &QPushButton::clicked, onBack);
        title = label(name, "screenTitle");
        bar->addWidget(back);
        bar->addWidget(title, 1);
        bar->addSpacing(60);   // keeps the title centred
        body->addLayout(bar);
    }

    virtual void focusFirst() {}
    virtual void rotate(int steps) { focusNextPrevChild(steps > 0); }
    virtual void select() {
        if (auto* b = qobject_cast<QPushButton*>(focusWidget())) b->click();
        else focusFirst();
    }
};
