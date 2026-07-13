#include "dao_sensitive_word.h"
#include "db_manager.h"
#include <QSqlQuery>
#include <QSqlDatabase>

bool DaoSensitiveWord::addSensitiveWord(const QString& word, int created_by) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    query.prepare("INSERT INTO t_sensitive_word (word, created_by) VALUES (?, ?)");
    query.addBindValue(word);
    query.addBindValue(created_by);
    bool ok = query.exec();
    query.finish();
    return ok;
}

bool DaoSensitiveWord::deleteSensitiveWord(int word_id) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    query.prepare("DELETE FROM t_sensitive_word WHERE word_id = ?");
    query.addBindValue(word_id);
    bool ok = query.exec();
    query.finish();
    return ok;
}

QList<SensitiveWordInfo> DaoSensitiveWord::queryAllSensitiveWords() {
    QList<SensitiveWordInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return list;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT word_id, word, create_time, created_by "
                  "FROM t_sensitive_word ORDER BY word_id");
    if (query.exec()) {
        while (query.next()) {
            SensitiveWordInfo info;
            info.word_id = query.value(0).toInt();
            info.word = query.value(1).toString();
            info.create_time = query.value(2).toString();
            info.created_by = query.value(3).toInt();
            list.append(info);
        }
    }
    query.finish();
    return list;
}

bool DaoSensitiveWord::isSensitive(const QString& content) {
    QList<SensitiveWordInfo> words = queryAllSensitiveWords();
    for (const auto& sw : words) {
        if (content.contains(sw.word, Qt::CaseInsensitive)) {
            return true;
        }
    }
    return false;
}

QString DaoSensitiveWord::filterSensitiveWords(const QString& content) {
    QString filtered = content;
    QList<SensitiveWordInfo> words = queryAllSensitiveWords();
    for (const auto& sw : words) {
        QString replacement(sw.word.length(), '*');
        filtered.replace(sw.word, replacement, Qt::CaseInsensitive);
    }
    return filtered;
}
