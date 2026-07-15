#include "font_awesome.h"
#include <QFontDatabase>
#include <QDebug>
#include <QFile>

FontAwesome::FontAwesome() {
}

FontAwesome::~FontAwesome() {
}

FontAwesome& FontAwesome::instance() {
    static FontAwesome instance;
    return instance;
}

bool FontAwesome::init() {
    qDebug() << "[FontAwesome] Initializing...";
    
    QString fontPath = ":/fonts/fontawesome-solid.otf";
    int fontId = QFontDatabase::addApplicationFont(fontPath);
    
    if (fontId == -1) {
        qWarning() << "[FontAwesome] Failed to load font from resource:" << fontPath;
        
        QString diskPath = "res/icons/fontawesome/fontawesome-free-7.3.0-desktop/otfs/Font Awesome 7 Free-Solid-900.otf";
        fontId = QFontDatabase::addApplicationFont(diskPath);
        if (fontId == -1) {
            qWarning() << "[FontAwesome] Failed to load font from disk:" << diskPath;
            return false;
        }
        qDebug() << "[FontAwesome] Loaded font from disk:" << diskPath;
    } else {
        qDebug() << "[FontAwesome] Loaded font from resource:" << fontPath;
    }
    
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(fontId);
    if (fontFamilies.isEmpty()) {
        qWarning() << "[FontAwesome] No font families found";
        return false;
    }
    
    m_font = QFont(fontFamilies.first());
    qDebug() << "[FontAwesome] Font family:" << fontFamilies.first();
    
    m_icons["user"] = QString(QChar(0xf007));
    m_icons["lock"] = QString(QChar(0xf023));
    m_icons["eye"] = QString(QChar(0xf06e));
    m_icons["eye-slash"] = QString(QChar(0xf070));
    m_icons["id-card"] = QString(QChar(0xf2c2));
    m_icons["building"] = QString(QChar(0xf1ad));
    m_icons["graduation-cap"] = QString(QChar(0xf19d));
    m_icons["phone"] = QString(QChar(0xf095));
    m_icons["calendar"] = QString(QChar(0xf133));
    m_icons["home"] = QString(QChar(0xf015));
    m_icons["file"] = QString(QChar(0xf15b));
    m_icons["book"] = QString(QChar(0xf02d));
    m_icons["user-circle"] = QString(QChar(0xf2bd));
    m_icons["info"] = QString(QChar(0xf129));
    m_icons["circle-question"] = QString(QChar(0xf059));
    m_icons["pencil"] = QString(QChar(0xf303));
    m_icons["video"] = QString(QChar(0xf03d));
    m_icons["users"] = QString(QChar(0xf0c0));
    m_icons["play-circle"] = QString(QChar(0xf144));
    m_icons["gear"] = QString(QChar(0xf013));
    m_icons["plus"] = QString(QChar(0xf067));
    m_icons["trash"] = QString(QChar(0xf1f8));
    m_icons["clipboard-list"] = QString(QChar(0xf46d));
    m_icons["chevron-down"] = QString(QChar(0xf078));
    m_icons["chalkboard"] = QString(QChar(0xf51b));
    m_icons["send"] = QString(QChar(0xf1d8));
    m_icons["undo"] = QString(QChar(0xf0e2));
    m_icons["search"] = QString(QChar(0xf002));
    m_icons["bell"] = QString(QChar(0xf0f3));
    m_icons["sync"] = QString(QChar(0xf021));
    m_icons["clipboard-check"] = QString(QChar(0xf46c));
    m_icons["file-export"] = QString(QChar(0xf56e));
    m_icons["pen-to-square"] = QString(QChar(0xf044));
    m_icons["download"] = QString(QChar(0xf019));
    m_icons["check"] = QString(QChar(0xf00c));
    m_icons["times"] = QString(QChar(0xf00d));
    m_icons["upload"] = QString(QChar(0xf574));
    m_icons["paperclip"] = QString(QChar(0xf0c6));
    m_icons["file-lines"] = QString(QChar(0xf15c));
    m_icons["video"] = QString(QChar(0xf03d));
    m_icons["video-slash"] = QString(QChar(0xf4e2));
    m_icons["circle-play"] = QString(QChar(0xf144));
    m_icons["circle-stop"] = QString(QChar(0xf28d));
    m_icons["file-upload"] = QString(QChar(0xf574));
    m_icons["file-circle-xmark"] = QString(QChar(0xe5ec));
    m_icons["microphone"] = QString(QChar(0xf130));
    m_icons["microphone-slash"] = QString(QChar(0xf131));
    m_icons["camera-slash"] = QString(QChar(0xf083));
    m_icons["expand"] = QString(QChar(0xf065));
    m_icons["compress"] = QString(QChar(0xf066));
    m_icons["paper-plane"] = QString(QChar(0xf1d8));
    m_icons["xmark"] = QString(QChar(0xf00d));
    
    qDebug() << "[FontAwesome] Initialized successfully with" << m_icons.size() << "icons";
    return true;
}

QFont FontAwesome::font(int size) const {
    QFont f = m_font;
    f.setPixelSize(size);
    return f;
}

QString FontAwesome::icon(const QString& name) const {
    return m_icons.value(name, QString());
}