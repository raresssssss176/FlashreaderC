#include "UI/reader.h"
#include "UI/theme.h"
#include "navigation.h"

class HomeScreen : public Screen {
public:
    QPushButton* settings = button(QStringLiteral("\u2699"), "icon");
    QPushButton* cont = button("CONTINUA");
    QPushButton* library = button("BIBLIOTECA");
    QPushButton* store = button("MAGAZIN");

    HomeScreen() : Screen("", nullptr) {
        settings->setFixedSize(52, 46);
        body->addWidget(settings, 0, Qt::AlignRight);
        body->addStretch(1);
        for (auto* b : {cont, library, store}) {
            b->setFixedSize(330, 62);
            body->addWidget(b, 0, Qt::AlignHCenter);
            body->addSpacing(26);
        }
        body->addStretch(1);
        body->addWidget(label("nicio carte inceputa"));
        body->addWidget(label("rotita / potentiometru = sus-jos      SPATIU = selecteaza"));
    }
    void focusFirst() override { cont->setFocus(); }
};

class Router : public QStackedWidget {
    QList<int> history;
public:
    Router() {
        auto back = [this] { goBack(); };
        auto* home = new HomeScreen;
        addWidget(home);                               // 0
        addWidget(new Screen("BIBLIOTECA", back));     // 1  TODO: port
        addWidget(new Screen("MAGAZIN", back));        // 2  TODO: port
        addWidget(new Screen("SETARI", back));         // 3  TODO: port
        addWidget(new ReaderScreen(back));             // 4

        // Keyboard stands in for the encoder. Call the same three from your GPIO code.
        auto key = [this](int k, std::function<void()> f) {
            connect(new QShortcut(QKeySequence(k), this), &QShortcut::activated, f);
        };
        key(Qt::Key_Up,     [this] { current()->rotate(-1); });
        key(Qt::Key_Down,   [this] { current()->rotate(1); });
        key(Qt::Key_Return, [this] { current()->select(); });
        key(Qt::Key_Escape, [this] { goBack(); });

        connect(home->cont, &QPushButton::clicked, [this] { go(4); });
        connect(home->library, &QPushButton::clicked, [this] { go(1); });
        connect(home->store, &QPushButton::clicked, [this] { go(2); });
        connect(home->settings, &QPushButton::clicked, [this] { go(3); });
    }

    Screen* current() { return static_cast<Screen*>(currentWidget()); }
    void go(int i) {
        history.append(currentIndex());
        setCurrentIndex(i);
        current()->focusFirst();
    }
    void goBack() {
        if (history.isEmpty()) return;
        setCurrentIndex(history.takeLast());
        current()->focusFirst();
    }
};

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    app.setStyleSheet(stylesheet(true));
    Router router;
    Navigation encoder(
    [&](int step) { router.current()->rotate(step); },
    [&] { router.current()->select(); },
    [&] { router.goBack(); });
    router.resize(800, 480);
    router.show();
    router.current()->focusFirst();
    return app.exec();
}
