#ifndef FONT_AWESOME_H
#define FONT_AWESOME_H

#include <QFont>
#include <QColor>
#include <QString>
#include <QMap>

class FontAwesome {
public:
    static FontAwesome& instance();
    
    bool init();
    QFont font(int size = 16) const;
    QString icon(const QString& name) const;
    
private:
    FontAwesome();
    ~FontAwesome();
    
    QFont m_font;
    QMap<QString, QString> m_icons;
};

#endif // FONT_AWESOME_H