#pragma once
#include <QString>

inline QString stylesheet(bool night) {
    QString s = R"(
QWidget { background-color: @bg; color: @text; font-family: "DejaVu Sans", "Segoe UI", Arial, sans-serif; }
QLabel#screenTitle { font-size: 20px; font-weight: bold; letter-spacing: 2px; }
QLabel#hint { color: @dim; font-size: 13px; }
QPushButton { background-color: @bg; color: @text; font-size: 18px; border: 1px solid @text; border-radius: 0px; padding: 14px; }
QPushButton:focus, QPushButton:pressed { background-color: @text; color: @bg; }
QPushButton:disabled { color: @dim; border-color: @line; }
QPushButton#ghost { border: 1px solid @line; font-size: 16px; padding: 8px 12px; }
QPushButton#icon { border: 1px solid @line; font-size: 22px; padding: 6px; }
QPushButton#flat { border: none; font-size: 24px; padding: 4px 10px; }
QProgressBar { background: @alt; border: none; max-height: 3px; color: transparent; }
QProgressBar::chunk { background: @text; }
)";
    s.replace("@bg", night ? "#000000" : "#FFFFFF");
    s.replace("@text", night ? "#FFFFFF" : "#000000");
    s.replace("@dim", night ? "#9A9A9A" : "#666666");
    s.replace("@line", night ? "#4A4A4A" : "#B5B5B5");
    s.replace("@alt", night ? "#1C1C1C" : "#EFEFEF");
    return s;
}
