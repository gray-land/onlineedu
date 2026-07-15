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
        QString dsn = QString("DRIVER={%1};SERVER=%2;DATABASE=%3;UID=%4;PWD=%5;PORT=%6;CONNECTION TIMEOUT=5;")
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

    // ===== 教师白名单表 =====
    query.exec("SHOW COLUMNS FROM teacher_whitelist LIKE 'id'");
    if (!query.next()) {
        qDebug() << "[DB] Creating teacher_whitelist table";
        query.exec("CREATE TABLE IF NOT EXISTS teacher_whitelist ("
                   "id INT AUTO_INCREMENT PRIMARY KEY, "
                   "work_id VARCHAR(32) NOT NULL UNIQUE COMMENT '教师工号', "
                   "department VARCHAR(64) COMMENT '所属院系', "
                   "subject VARCHAR(64) COMMENT '授课科目', "
                   "teacher_name VARCHAR(32) COMMENT '教师姓名', "
                   "create_time DATETIME DEFAULT CURRENT_TIMESTAMP"
                   ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
        if (query.lastError().isValid()) {
            qWarning() << "[DB] Failed to create teacher_whitelist:" << query.lastError().text();
        } else {
            qDebug() << "[DB] Created teacher_whitelist table successfully";
        }
    }
    query.finish();

    // ===== 补全已有用户表字段 =====
    query.exec("SHOW COLUMNS FROM t_user LIKE 'student_id'");
    if (!query.next()) {
        qDebug() << "[DB] Adding missing columns to t_user";
        query.exec("ALTER TABLE t_user ADD COLUMN student_id VARCHAR(32) DEFAULT NULL COMMENT '学号'");
        query.exec("ALTER TABLE t_user ADD COLUMN class_name VARCHAR(64) DEFAULT NULL COMMENT '班级'");
        query.exec("ALTER TABLE t_user ADD COLUMN enrollment_year VARCHAR(10) DEFAULT NULL COMMENT '入学年份'");
        query.exec("ALTER TABLE t_user ADD COLUMN work_id VARCHAR(32) DEFAULT NULL COMMENT '教师工号'");
        query.exec("ALTER TABLE t_user ADD COLUMN department VARCHAR(64) DEFAULT NULL COMMENT '所属院系'");
        query.exec("ALTER TABLE t_user ADD COLUMN subject VARCHAR(64) DEFAULT NULL COMMENT '授课科目'");
    }
    query.finish();

    // ===== 补全已有账号的角色标识 =====
    qDebug() << "[DB] Fixing existing user roles identification";
    // 确保管理员 role=1
    query.exec("UPDATE t_user SET role = 1 WHERE username = 'admin' AND role != 1");
    // 确保已有教师 role=2 (根据 work_id 不为空判断)
    query.exec("UPDATE t_user SET role = 2 WHERE work_id IS NOT NULL AND work_id != '' AND role != 2 AND role != 1");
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

    // ===== 课程班级表 =====
    // 先销毁可能存在的旧表（schema 不匹配时会导致后续查询失败）
    query.exec("SHOW COLUMNS FROM course_class LIKE 'teacher_id'");
    if (!query.next()) {
        // 旧表缺少 teacher_id 列，需要重建
        qDebug() << "[DB] Old course_class table schema mismatch, dropping and recreating";
        query.finish();
        query.exec("DROP TABLE IF EXISTS course_enrollment");
        query.finish();
        query.exec("DROP TABLE IF EXISTS course_class");
        query.finish();
    }
    query.finish();

    query.exec("SHOW COLUMNS FROM course_class LIKE 'class_id'");
    if (!query.next()) {
        qDebug() << "[DB] Creating course_class table";
        query.exec("CREATE TABLE IF NOT EXISTS course_class ("
                   "class_id INT AUTO_INCREMENT PRIMARY KEY, "
                   "course_id INT NOT NULL, "
                   "teacher_id INT NOT NULL, "
                   "class_name VARCHAR(64) NOT NULL, "
                   "invite_code VARCHAR(8) NOT NULL, "
                   "create_time DATETIME DEFAULT CURRENT_TIMESTAMP, "
                   "FOREIGN KEY (course_id) REFERENCES t_course(course_id)"
                   ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
        if (query.lastError().isValid()) {
            qWarning() << "[DB] Failed to create course_class:" << query.lastError().text();
        } else {
            qDebug() << "[DB] Created course_class table successfully";
        }
    }
    query.finish();

    // ===== 选课登记表 =====
    query.exec("SHOW COLUMNS FROM course_enrollment LIKE 'enroll_id'");
    if (!query.next()) {
        qDebug() << "[DB] Creating course_enrollment table";
        query.exec("CREATE TABLE IF NOT EXISTS course_enrollment ("
                   "enroll_id INT AUTO_INCREMENT PRIMARY KEY, "
                   "class_id INT NOT NULL, "
                   "stu_id INT NOT NULL, "
                   "enroll_time DATETIME DEFAULT CURRENT_TIMESTAMP, "
                   "UNIQUE KEY uk_class_stu (class_id, stu_id)"
                   ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
        if (query.lastError().isValid()) {
            qWarning() << "[DB] Failed to create course_enrollment:" << query.lastError().text();
        } else {
            qDebug() << "[DB] Created course_enrollment table successfully";
        }
    }
    query.finish();

    qDebug() << "[DB] Cleaning up stale live stream records";
    // 确保 live_stream 有 danmaku_enabled 字段
    query.exec("SHOW COLUMNS FROM live_stream LIKE 'danmaku_enabled'");
    if (!query.next()) {
        qDebug() << "[DB] Adding danmaku_enabled column to live_stream";
        query.finish();
        query.exec("ALTER TABLE live_stream ADD COLUMN danmaku_enabled TINYINT DEFAULT 1");
    }
    query.finish();
    query.exec("UPDATE live_stream SET status = 0, end_time = NOW() "
               "WHERE status = 1");
    if (query.lastError().isValid()) {
        qWarning() << "[DB] Failed to clean stale live streams:" << query.lastError().text();
    } else {
        qDebug() << "[DB] Stale live streams cleaned";
    }
    query.finish();
}
