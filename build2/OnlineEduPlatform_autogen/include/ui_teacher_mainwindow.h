/********************************************************************************
** Form generated from reading UI file 'teacher_mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TEACHER_MAINWINDOW_H
#define UI_TEACHER_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_TeacherMainWindow
{
public:
    QWidget *centralWidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *topBarLayout;
    QLabel *teacherInfoLabel;
    QSpacerItem *topBarSpacer;
    QPushButton *logoutBtn;
    QHBoxLayout *courseOpsLayout;
    QPushButton *createCourseBtn;
    QPushButton *startLiveBtn;
    QPushButton *endLiveBtn;
    QPushButton *viewRecordBtn;
    QSpacerItem *courseOpsSpacer;
    QPushButton *viewHomeworkBtn;
    QPushButton *gradeHomeworkBtn;
    QPushButton *createHomeworkBtn;
    QTableWidget *courseTable;
    QTableWidget *homeworkTable;

    void setupUi(QMainWindow *TeacherMainWindow)
    {
        if (TeacherMainWindow->objectName().isEmpty())
            TeacherMainWindow->setObjectName("TeacherMainWindow");
        TeacherMainWindow->resize(1200, 800);
        centralWidget = new QWidget(TeacherMainWindow);
        centralWidget->setObjectName("centralWidget");
        verticalLayout = new QVBoxLayout(centralWidget);
        verticalLayout->setObjectName("verticalLayout");
        topBarLayout = new QHBoxLayout();
        topBarLayout->setObjectName("topBarLayout");
        teacherInfoLabel = new QLabel(centralWidget);
        teacherInfoLabel->setObjectName("teacherInfoLabel");

        topBarLayout->addWidget(teacherInfoLabel);

        topBarSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        topBarLayout->addItem(topBarSpacer);

        logoutBtn = new QPushButton(centralWidget);
        logoutBtn->setObjectName("logoutBtn");

        topBarLayout->addWidget(logoutBtn);


        verticalLayout->addLayout(topBarLayout);

        courseOpsLayout = new QHBoxLayout();
        courseOpsLayout->setObjectName("courseOpsLayout");
        createCourseBtn = new QPushButton(centralWidget);
        createCourseBtn->setObjectName("createCourseBtn");

        courseOpsLayout->addWidget(createCourseBtn);

        startLiveBtn = new QPushButton(centralWidget);
        startLiveBtn->setObjectName("startLiveBtn");

        courseOpsLayout->addWidget(startLiveBtn);

        endLiveBtn = new QPushButton(centralWidget);
        endLiveBtn->setObjectName("endLiveBtn");

        courseOpsLayout->addWidget(endLiveBtn);

        viewRecordBtn = new QPushButton(centralWidget);
        viewRecordBtn->setObjectName("viewRecordBtn");

        courseOpsLayout->addWidget(viewRecordBtn);

        courseOpsSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        courseOpsLayout->addItem(courseOpsSpacer);

        viewHomeworkBtn = new QPushButton(centralWidget);
        viewHomeworkBtn->setObjectName("viewHomeworkBtn");

        courseOpsLayout->addWidget(viewHomeworkBtn);

        gradeHomeworkBtn = new QPushButton(centralWidget);
        gradeHomeworkBtn->setObjectName("gradeHomeworkBtn");

        courseOpsLayout->addWidget(gradeHomeworkBtn);

        createHomeworkBtn = new QPushButton(centralWidget);
        createHomeworkBtn->setObjectName("createHomeworkBtn");

        courseOpsLayout->addWidget(createHomeworkBtn);


        verticalLayout->addLayout(courseOpsLayout);

        courseTable = new QTableWidget(centralWidget);
        courseTable->setObjectName("courseTable");
        courseTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        courseTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        courseTable->setAlternatingRowColors(true);

        verticalLayout->addWidget(courseTable);

        homeworkTable = new QTableWidget(centralWidget);
        homeworkTable->setObjectName("homeworkTable");
        homeworkTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        homeworkTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        homeworkTable->setAlternatingRowColors(true);

        verticalLayout->addWidget(homeworkTable);

        TeacherMainWindow->setCentralWidget(centralWidget);

        retranslateUi(TeacherMainWindow);

        QMetaObject::connectSlotsByName(TeacherMainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *TeacherMainWindow)
    {
        TeacherMainWindow->setWindowTitle(QCoreApplication::translate("TeacherMainWindow", "\346\225\231\345\270\210\347\253\257 - \345\234\250\347\272\277\346\225\231\350\202\262\345\271\263\345\217\260", nullptr));
        teacherInfoLabel->setText(QCoreApplication::translate("TeacherMainWindow", "\345\275\223\345\211\215\346\225\231\345\270\210\357\274\232", nullptr));
        teacherInfoLabel->setStyleSheet(QCoreApplication::translate("TeacherMainWindow", "font-size: 14px; font-weight: bold;", nullptr));
        logoutBtn->setText(QCoreApplication::translate("TeacherMainWindow", "\351\200\200\345\207\272\347\231\273\345\275\225", nullptr));
        createCourseBtn->setText(QCoreApplication::translate("TeacherMainWindow", "\346\226\260\345\273\272\350\257\276\347\250\213", nullptr));
        startLiveBtn->setText(QCoreApplication::translate("TeacherMainWindow", "\345\274\200\345\220\257\347\233\264\346\222\255", nullptr));
        endLiveBtn->setText(QCoreApplication::translate("TeacherMainWindow", "\347\273\223\346\235\237\347\233\264\346\222\255", nullptr));
        viewRecordBtn->setText(QCoreApplication::translate("TeacherMainWindow", "\346\237\245\347\234\213\345\275\225\346\222\255", nullptr));
        viewHomeworkBtn->setText(QCoreApplication::translate("TeacherMainWindow", "\346\237\245\347\234\213\344\275\234\344\270\232", nullptr));
        gradeHomeworkBtn->setText(QCoreApplication::translate("TeacherMainWindow", "\346\211\271\346\224\271\344\275\234\344\270\232", nullptr));
        createHomeworkBtn->setText(QCoreApplication::translate("TeacherMainWindow", "\346\226\260\345\273\272\344\275\234\344\270\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class TeacherMainWindow: public Ui_TeacherMainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TEACHER_MAINWINDOW_H
