#ifndef STYLE_MANAGER_H
#define STYLE_MANAGER_H

#include <QString>
#include <QApplication>
#include <QFile>

class StyleManager {
public:
    static QString loadGlobalStyle() {
        QString stylePath = QApplication::applicationDirPath() + "/res/style/global_style.qss";
        QFile styleFile(stylePath);
        if (styleFile.open(QFile::ReadOnly)) {
            return QString::fromUtf8(styleFile.readAll());
        }
        return QString();
    }

    static void applyGlobalStyle(QApplication& app) {
        QString style = loadGlobalStyle();
        if (!style.isEmpty()) {
            app.setStyleSheet(style);
        }
    }

    static QString getPrimaryButtonStyle() {
        return "QPushButton { background-color: #5A7FA6; color: #FFFFFF; border: none; "
               "border-radius: 6px; padding: 6px 16px; font-size: 12px; } "
               "QPushButton:hover { background-color: #6B8FB8; } "
               "QPushButton:disabled { background-color: #B4C5D9; }";
    }

    static QString getSecondaryButtonStyle() {
        return "QPushButton { background-color: #FFFFFF; color: #5A7FA6; border: 1px solid #5A7FA6; "
               "border-radius: 6px; padding: 6px 16px; font-size: 12px; } "
               "QPushButton:hover { background-color: #F0F4F8; }";
    }

    static QString getDangerButtonStyle() {
        return "QPushButton { background-color: #C97070; color: #FFFFFF; border: none; "
               "border-radius: 6px; padding: 6px 16px; font-size: 12px; } "
               "QPushButton:hover { background-color: #D98080; }";
    }

    static QString getOutlineButtonStyle() {
        return "QPushButton { background-color: #FFFFFF; color: #4A5568; border: 1px solid #E6E9EF; "
               "border-radius: 6px; padding: 6px 16px; font-size: 12px; } "
               "QPushButton:hover { background-color: #F7F8FA; }";
    }
};

#endif // STYLE_MANAGER_H
