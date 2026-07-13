#ifndef DAO_SENSITIVE_WORD_H
#define DAO_SENSITIVE_WORD_H

#include <QString>
#include <QList>

struct SensitiveWordInfo {
    int word_id;
    QString word;
    QString create_time;
    int created_by;
};

class DaoSensitiveWord {
public:
    bool addSensitiveWord(const QString& word, int created_by);
    bool deleteSensitiveWord(int word_id);
    QList<SensitiveWordInfo> queryAllSensitiveWords();
    bool isSensitive(const QString& content);
    QString filterSensitiveWords(const QString& content);
};

#endif // DAO_SENSITIVE_WORD_H
