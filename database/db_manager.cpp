#include "db_manager.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QDebug>

QString DbManager::escapeString(const QString& str) {
    QString escaped = str;
    escaped.replace("'", "''");
    escaped.replace("\\", "\\\\");
    return escaped;
}

bool DbManager::execSQL(const QString& sql) {
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);
    bool result = query.exec(sql);
    if (!result) {
        qDebug() << "[DB] SQL failed:" << sql.left(100) << "Error:" << query.lastError().text();
    }
    query.finish();
    return result;
}

QSqlQuery DbManager::execSQLWithResult(const QString& sql) {
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);
    if (!query.exec(sql)) {
        qDebug() << "[DB] SQL failed:" << sql.left(100) << "Error:" << query.lastError().text();
    }
    return query;
}

QVariant DbManager::getLastInsertId() {
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);
    if (query.exec("SELECT LAST_INSERT_ID()")) {
        if (query.next()) {
            QVariant id = query.value(0);
            query.finish();
            return id;
        }
    }
    query.finish();
    return QVariant();
}

DbManager::DbManager() : m_connected(false) {
}

DbManager::~DbManager() {
}

DbManager& DbManager::getInstance() {
    static DbManager instance;
    return instance;
}

bool DbManager::initConnection(const QString& host, const QString& dbName,
                               const QString& user, const QString& password,
                               int port) {
    if (QSqlDatabase::contains(QSqlDatabase::defaultConnection)) {
        QSqlDatabase db = QSqlDatabase::database(QSqlDatabase::defaultConnection);
        if (db.isOpen()) {
            m_connected = true;
            return true;
        }
    }

    QStringList driverNames = {
        "MySQL ODBC 9.7 Unicode Driver",
        "MySQL ODBC 9.7 ANSI Driver",
        "MySQL ODBC 8.4 Unicode Driver",
        "MySQL ODBC 8.0 Unicode Driver",
        "MySQL ODBC 8.0 ANSI Driver",
        "MySQL ODBC 5.3 Unicode Driver",
        "MySQL ODBC 5.3 ANSI Driver",
        "MySQL ODBC 5.2 Unicode Driver",
        "MySQL ODBC 5.2 ANSI Driver",
        "MySQL ODBC 5.1 Unicode Driver",
        "MySQL ODBC 5.1 ANSI Driver",
        "MySQL ODBC 3.51 Driver",
        "MySQL",
    };

    for (const QString& driver : driverNames) {
        if (QSqlDatabase::contains(QSqlDatabase::defaultConnection)) {
            QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
        }

        QSqlDatabase db = QSqlDatabase::addDatabase("QODBC", QSqlDatabase::defaultConnection);
        // MySQL 8.x ODBC 连接串：添加 NO_CATALOG 和 CHARSET 确保兼容性
        QString dsn = QString("DRIVER={%1};SERVER=%2;DATABASE=%3;UID=%4;PWD=%5;PORT=%6;CONNECTION TIMEOUT=5;NO_CATALOG=1;CHARSET=utf8mb4;")
                          .arg(driver).arg(host).arg(dbName).arg(user).arg(password).arg(port);
        db.setDatabaseName(dsn);

        qDebug() << "Trying ODBC driver:" << driver;

        if (db.open()) {
            m_connected = true;
            qDebug() << "Database connected successfully via ODBC with driver:" << driver;
            checkAndFixTables();
            return true;
        }

        qWarning() << "Failed to connect with driver" << driver << ":" << db.lastError().text();
    }

    m_connected = false;
    qWarning() << "All ODBC drivers failed. Please check MySQL server connection.";
    return false;
}

void DbManager::closeConnection() {
    if (QSqlDatabase::contains(QSqlDatabase::defaultConnection)) {
        QSqlDatabase db = QSqlDatabase::database(QSqlDatabase::defaultConnection);
        db.close();
        m_connected = false;
    }
}

bool DbManager::beginTransaction() {
    QSqlDatabase db = QSqlDatabase::database();
    return db.transaction();
}

bool DbManager::commitTransaction() {
    QSqlDatabase db = QSqlDatabase::database();
    return db.commit();
}

bool DbManager::rollbackTransaction() {
    QSqlDatabase db = QSqlDatabase::database();
    return db.rollback();
}

bool DbManager::isConnected() const {
    return m_connected;
}

void DbManager::checkAndFixTables() {
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);

    query.exec("SHOW COLUMNS FROM t_homework LIKE 'correct_type'");
    if (!query.next()) {
        qDebug() << "[DB] Adding missing column 'correct_type' to t_homework";
        query.exec("ALTER TABLE t_homework ADD COLUMN correct_type TINYINT DEFAULT 0 COMMENT '0手动批改 1系统归档无需批改'");
        if (query.lastError().isValid()) {
            qWarning() << "[DB] Failed to add correct_type:" << query.lastError().text();
        } else {
            qDebug() << "[DB] Added correct_type column successfully";
        }
    }
    query.finish();

    query.exec("SHOW COLUMNS FROM t_homework LIKE 'is_cancel'");
    if (!query.next()) {
        qDebug() << "[DB] Adding missing column 'is_cancel' to t_homework";
        query.exec("ALTER TABLE t_homework ADD COLUMN is_cancel TINYINT DEFAULT 0 COMMENT '0正常 1已撤回作废'");
        if (query.lastError().isValid()) {
            qWarning() << "[DB] Failed to add is_cancel:" << query.lastError().text();
        } else {
            qDebug() << "[DB] Added is_cancel column successfully";
        }
    }
    query.finish();

    query.exec("SHOW COLUMNS FROM t_homework_submit LIKE 'submit_id'");
    if (!query.next()) {
        qDebug() << "[DB] Creating t_homework_submit table";
        query.exec("CREATE TABLE IF NOT EXISTS t_homework_submit (submit_id INT AUTO_INCREMENT PRIMARY KEY, homework_id INT NOT NULL, stu_id INT NOT NULL, content TEXT, version INT DEFAULT 1, is_late TINYINT DEFAULT 0, score TINYINT, level VARCHAR(10), teacher_comment VARCHAR(1024), submit_time DATETIME DEFAULT CURRENT_TIMESTAMP, correct_time DATETIME, status TINYINT DEFAULT 0, FOREIGN KEY (homework_id) REFERENCES t_homework(hw_id), FOREIGN KEY (stu_id) REFERENCES t_user(user_id)) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
        if (query.lastError().isValid()) {
            qWarning() << "[DB] Failed to create t_homework_submit:" << query.lastError().text();
        } else {
            qDebug() << "[DB] Created t_homework_submit table successfully";
        }
    }
    query.finish();

    query.exec("SHOW COLUMNS FROM t_homework_file LIKE 'submit_id'");
    if (!query.next()) {
        qDebug() << "[DB] Adding missing column 'submit_id' to t_homework_file";
        query.exec("ALTER TABLE t_homework_file ADD COLUMN submit_id INT");
        if (query.lastError().isValid()) {
            qWarning() << "[DB] Failed to add submit_id:" << query.lastError().text();
        } else {
            qDebug() << "[DB] Added submit_id column successfully";
        }
    }
    query.finish();

    query.exec("SHOW COLUMNS FROM t_student_course LIKE 'sc_id'");
    if (!query.next()) {
        qDebug() << "[DB] Creating t_student_course table";
        query.exec("CREATE TABLE IF NOT EXISTS t_student_course (sc_id INT AUTO_INCREMENT PRIMARY KEY, stu_id INT NOT NULL, course_id INT NOT NULL, enroll_time DATETIME DEFAULT CURRENT_TIMESTAMP, FOREIGN KEY (stu_id) REFERENCES t_user(user_id), FOREIGN KEY (course_id) REFERENCES t_course(course_id), UNIQUE KEY uk_stu_course (stu_id, course_id)) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
        if (query.lastError().isValid()) {
            qWarning() << "[DB] Failed to create t_student_course:" << query.lastError().text();
        }
    }
    query.finish();

    query.exec("SHOW COLUMNS FROM t_sensitive_word LIKE 'word_id'");
    if (!query.next()) {
        qDebug() << "[DB] Creating t_sensitive_word table";
        query.exec("CREATE TABLE IF NOT EXISTS t_sensitive_word ("
                   "word_id INT AUTO_INCREMENT PRIMARY KEY,"
                   "word VARCHAR(128) NOT NULL UNIQUE,"
                   "create_time DATETIME DEFAULT CURRENT_TIMESTAMP,"
                   "created_by INT,"
                   "FOREIGN KEY (created_by) REFERENCES t_user(user_id)"
                   ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
        if (query.lastError().isValid()) {
            qWarning() << "[DB] Failed to create t_sensitive_word:" << query.lastError().text();
        } else {
            qDebug() << "[DB] Created t_sensitive_word table successfully";
        }
    }
    query.finish();

    qDebug() << "[DB] Auto-enrolling students to approved courses";
    query.exec("INSERT IGNORE INTO t_student_course (stu_id, course_id) SELECT u.user_id, c.course_id FROM t_user u CROSS JOIN t_course c WHERE u.role = 0 AND c.status = 1");
    if (query.lastError().isValid()) {
        qWarning() << "[DB] Failed to auto-enroll:" << query.lastError().text();
    } else {
        qDebug() << "[DB] Auto-enroll completed, affected:" << query.numRowsAffected();
    }
    query.finish();

    query.exec("SHOW COLUMNS FROM t_operation_log LIKE 'log_id'");
    if (!query.next()) {
        qDebug() << "[DB] Creating t_operation_log table";
        query.exec("CREATE TABLE IF NOT EXISTS t_operation_log (log_id INT AUTO_INCREMENT PRIMARY KEY, user_id INT NOT NULL, user_name VARCHAR(32), user_role TINYINT NOT NULL, operation_type VARCHAR(32) NOT NULL, operation_target VARCHAR(64), target_id INT, operation_detail TEXT, operation_time DATETIME DEFAULT CURRENT_TIMESTAMP, ip_address VARCHAR(45), FOREIGN KEY (user_id) REFERENCES t_user(user_id)) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
        if (query.lastError().isValid()) {
            qWarning() << "[DB] Failed to create t_operation_log:" << query.lastError().text();
        } else {
            qDebug() << "[DB] Created t_operation_log table successfully";
        }
    }
    query.finish();
}
