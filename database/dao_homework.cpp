#include "dao_homework.h"
#include "db_manager.h"
#include <QSqlQuery>
#include <QSqlDatabase>

bool DaoHomework::submitHomework(const HomeworkInfo& homework) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("INSERT INTO t_homework (course_id, tea_id, hw_title, hw_content, "
                  "deadline, stu_id, file_path) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?)");
    query.addBindValue(homework.course_id);
    query.addBindValue(homework.tea_id);
    query.addBindValue(homework.hw_title);
    query.addBindValue(homework.hw_content);
    query.addBindValue(homework.deadline);
    query.addBindValue(homework.stu_id);
    query.addBindValue(homework.file_path);
    return query.exec();
}

QList<HomeworkInfo> DaoHomework::queryHomeworkList(int course_id) {
    QList<HomeworkInfo> list;
    QSqlQuery query;
    query.prepare("SELECT hw_id, course_id, tea_id, hw_title, hw_content, "
                  "deadline, stu_id, file_path, submit_time, score, comment "
                  "FROM t_homework WHERE course_id = ?");
    query.addBindValue(course_id);
    if (query.exec()) {
        while (query.next()) {
            HomeworkInfo hw;
            hw.hw_id = query.value(0).toInt();
            hw.course_id = query.value(1).toInt();
            hw.tea_id = query.value(2).toInt();
            hw.hw_title = query.value(3).toString();
            hw.hw_content = query.value(4).toString();
            hw.deadline = query.value(5).toString();
            hw.stu_id = query.value(6).toInt();
            hw.file_path = query.value(7).toString();
            hw.submit_time = query.value(8).toString();
            hw.score = query.value(9).toInt();
            hw.comment = query.value(10).toString();
            list.append(hw);
        }
    }
    return list;
}

QList<HomeworkInfo> DaoHomework::queryHomeworkByStudent(int stu_id) {
    QList<HomeworkInfo> list;
    QSqlQuery query;
    query.prepare("SELECT hw_id, course_id, tea_id, hw_title, hw_content, "
                  "deadline, stu_id, file_path, submit_time, score, comment "
                  "FROM t_homework WHERE stu_id = ?");
    query.addBindValue(stu_id);
    if (query.exec()) {
        while (query.next()) {
            HomeworkInfo hw;
            hw.hw_id = query.value(0).toInt();
            hw.course_id = query.value(1).toInt();
            hw.tea_id = query.value(2).toInt();
            hw.hw_title = query.value(3).toString();
            hw.hw_content = query.value(4).toString();
            hw.deadline = query.value(5).toString();
            hw.stu_id = query.value(6).toInt();
            hw.file_path = query.value(7).toString();
            hw.submit_time = query.value(8).toString();
            hw.score = query.value(9).toInt();
            hw.comment = query.value(10).toString();
            list.append(hw);
        }
    }
    return list;
}

QList<HomeworkInfo> DaoHomework::queryHomeworkByTeacher(int tea_id) {
    QList<HomeworkInfo> list;
    QSqlQuery query;
    query.prepare("SELECT hw_id, course_id, tea_id, hw_title, hw_content, "
                  "deadline, stu_id, file_path, submit_time, score, comment "
                  "FROM t_homework WHERE tea_id = ?");
    query.addBindValue(tea_id);
    if (query.exec()) {
        while (query.next()) {
            HomeworkInfo hw;
            hw.hw_id = query.value(0).toInt();
            hw.course_id = query.value(1).toInt();
            hw.tea_id = query.value(2).toInt();
            hw.hw_title = query.value(3).toString();
            hw.hw_content = query.value(4).toString();
            hw.deadline = query.value(5).toString();
            hw.stu_id = query.value(6).toInt();
            hw.file_path = query.value(7).toString();
            hw.submit_time = query.value(8).toString();
            hw.score = query.value(9).toInt();
            hw.comment = query.value(10).toString();
            list.append(hw);
        }
    }
    return list;
}

HomeworkInfo DaoHomework::queryHomeworkById(int hw_id) {
    HomeworkInfo hw;
    QSqlQuery query;
    query.prepare("SELECT hw_id, course_id, tea_id, hw_title, hw_content, "
                  "deadline, stu_id, file_path, submit_time, score, comment "
                  "FROM t_homework WHERE hw_id = ?");
    query.addBindValue(hw_id);
    if (query.exec() && query.next()) {
        hw.hw_id = query.value(0).toInt();
        hw.course_id = query.value(1).toInt();
        hw.tea_id = query.value(2).toInt();
        hw.hw_title = query.value(3).toString();
        hw.hw_content = query.value(4).toString();
        hw.deadline = query.value(5).toString();
        hw.stu_id = query.value(6).toInt();
        hw.file_path = query.value(7).toString();
        hw.submit_time = query.value(8).toString();
        hw.score = query.value(9).toInt();
        hw.comment = query.value(10).toString();
    }
    return hw;
}

bool DaoHomework::gradeHomework(int hw_id, int score, const QString& comment) {
    QSqlQuery query;
    query.prepare("UPDATE t_homework SET score = ?, comment = ? WHERE hw_id = ?");
    query.addBindValue(score);
    query.addBindValue(comment);
    query.addBindValue(hw_id);
    return query.exec();
}
