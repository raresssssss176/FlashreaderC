#pragma once
#include <QtWidgets>
#include <functional>

#ifdef __linux__
#include <fcntl.h>
#include <linux/gpio.h>
#include <sys/ioctl.h>
#include <unistd.h>
#endif

// BCM numbers:        physical pin 22, 24, 26
constexpr int PIN_CLK = 25, PIN_DT = 8, PIN_SW = 7;
constexpr int HOLD_MS = 1200;
constexpr int DEBOUNCE_MS = 10;

// Reads the encoder and calls your functions. On Windows it does nothing,
// so keep using the keyboard there.
class Navigation {
public:
    Navigation(std::function<void(int)> turn,
               std::function<void()> select,
               std::function<void()> back)
        : onTurn(turn), onSelect(select), onBack(back) {
#ifdef __linux__
        const int chip = open("/dev/gpiochip0", O_RDONLY);
        gpio_v2_line_request req{};
        req.offsets[0] = PIN_CLK;
        req.offsets[1] = PIN_DT;
        req.offsets[2] = PIN_SW;
        req.num_lines = 3;
        req.config.flags = GPIO_V2_LINE_FLAG_INPUT | GPIO_V2_LINE_FLAG_BIAS_PULL_UP;
        if (chip >= 0 && ioctl(chip, GPIO_V2_GET_LINE_IOCTL, &req) == 0)
            lines = req.fd;
        if (chip >= 0) close(chip);
        if (lines < 0) {
            qWarning("Encoder not available (are the pins used by another program?)");
            return;
        }
        int clk, dt, sw;
        if (read(clk, dt, sw)) state = (clk << 1) | dt;
        QObject::connect(&poll, &QTimer::timeout, [this] { sample(); });
        poll.setTimerType(Qt::PreciseTimer);
        poll.start(1);
#endif
    }

    ~Navigation() {
#ifdef __linux__
        if (lines >= 0) close(lines);
#endif
    }

private:
    std::function<void(int)> onTurn;
    std::function<void()> onSelect, onBack;

#ifdef __linux__
    int lines = -1;
    int state = 3, moved = 0;
    bool down = false, lastRaw = false, held = false;
    QTimer poll;
    QElapsedTimer stable, pressed;

    bool read(int& clk, int& dt, int& sw) {
        gpio_v2_line_values v{};
        v.mask = 0b111;
        if (ioctl(lines, GPIO_V2_LINE_GET_VALUES_IOCTL, &v) != 0) return false;
        clk = v.bits & 1;
        dt = (v.bits >> 1) & 1;
        sw = (v.bits >> 2) & 1;
        return true;
    }

    void sample() {
        int clk, dt, sw;
        if (!read(clk, dt, sw)) return;
        readRotation((clk << 1) | dt);
        readButton(sw == 0);   // pressed = LOW
    }

    // Right (clockwise) = +1: next option / higher WPM.
    // Left = -1: previous option / lower WPM.
    void readRotation(int now) {
        static const int table[16] = {0, -1, 1, 0,  1, 0, 0, -1,
                                      -1, 0, 0, 1,  0, 1, -1, 0};
        if (now == state) return;
        moved += table[(state << 2) | now];
        state = now;
        if (now != 3) return;          // wait for the next click position
        if (moved >= 2) onTurn(1);
        else if (moved <= -2) onTurn(-1);
        moved = 0;
    }

    // Short push = select. Hold = back (fires while still held).
    void readButton(bool raw) {
        if (raw != lastRaw) {
            lastRaw = raw;
            stable.start();
        }
        if (raw != down && stable.elapsed() >= DEBOUNCE_MS) {
            down = raw;
            if (down) {
                pressed.start();
                held = false;
            } else if (!held) {
                onSelect();
            }
        }
        if (down && !held && pressed.elapsed() >= HOLD_MS) {
            held = true;
            onBack();
        }
    }
#endif
};
