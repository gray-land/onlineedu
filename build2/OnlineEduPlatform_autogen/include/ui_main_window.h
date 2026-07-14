/********************************************************************************
** Form generated from reading UI file 'main_window.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAIN_WINDOW_H
#define UI_MAIN_WINDOW_H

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

class Ui_MainWindow
{
public:
    QWidget *centralWidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *welcomeLabel;
    QSpacerItem *horizontalSpacer;
    QPushButton *refreshBtn;
    QPushButton *liveClassBtn;
    QPushButton *watchLiveBtn;
    QPushButton *logoutBtn;
    QHBoxLayout *horizontalLayout_2;
    QVBoxLayout *verticalLayout_teacher;
    QLabel *teacherLabel;
    QHBoxLayout *teacherBtnLayout;
    QPushButton *createBtn;
    QPushButton *editBtn;
    QPushButton *deleteBtn;
    QPushButton *correctHomeworkBtn;
    QPushButton *manageHomeworkBtn;
    QSpacerItem *horizontalSpacer_2;
    QVBoxLayout *verticalLayout_admin;
    QLabel *adminLabel;
    QHBoxLayout *adminBtnLayout;
    QPushButton *approveBtn;
    QPushButton *rejectBtn;
    QPushButton *adminConsoleBtn;
    QSpacerItem *horizontalSpacer_3;
    QVBoxLayout *verticalLayout_student;
    QLabel *studentLabel;
    QHBoxLayout *studentBtnLayout;
    QPushButton *viewHomeworkBtn;
    QPushButton *interactBtn;
    QTableWidget *courseTable;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(900, 600);
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName("centralWidget");
        verticalLayout = new QVBoxLayout(centralWidget);
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        welcomeLabel = new QLabel(centralWidget);
        welcomeLabel->setObjectName("welcomeLabel");

        horizontalLayout->addWidget(welcomeLabel);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        refreshBtn = new QPushButton(centralWidget);
        refreshBtn->setObjectName("refreshBtn");

        horizontalLayout->addWidget(refreshBtn);

        liveClassBtn = new QPushButton(centralWidget);
        liveClassBtn->setObjectName("liveClassBtn");

        horizontalLayout->addWidget(liveClassBtn);

        watchLiveBtn = new QPushButton(centralWidget);
        watchLiveBtn->setObjectName("watchLiveBtn");

        horizontalLayout->addWidget(watchLiveBtn);

        logoutBtn = new QPushButton(centralWidget);
        logoutBtn->setObjectName("logoutBtn");

        horizontalLayout->addWidget(logoutBtn);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        verticalLayout_teacher = new QVBoxLayout();
        verticalLayout_teacher->setObjectName("verticalLayout_teacher");
        teacherLabel = new QLabel(centralWidget);
        teacherLabel->setObjectName("teacherLabel");

        verticalLayout_teacher->addWidget(teacherLabel);

        teacherBtnLayout = new QHBoxLayout();
        teacherBtnLayout->setObjectName("teacherBtnLayout");
        createBtn = new QPushButton(centralWidget);
        createBtn->setObjectName("createBtn");

        teacherBtnLayout->addWidget(createBtn);

        editBtn = new QPushButton(centralWidget);
        editBtn->setObjectName("editBtn");

        teacherBtnLayout->addWidget(editBtn);

        deleteBtn = new QPushButton(centralWidget);
        deleteBtn->setObjectName("deleteBtn");

        teacherBtnLayout->addWidget(deleteBtn);

        correctHomeworkBtn = new QPushButton(centralWidget);
        correctHomeworkBtn->setObjectName("correctHomeworkBtn");

        teacherBtnLayout->addWidget(correctHomeworkBtn);

        manageHomeworkBtn = new QPushButton(centralWidget);
        manageHomeworkBtn->setObjectName("manageHomeworkBtn");

        teacherBtnLayout->addWidget(manageHomeworkBtn);


        verticalLayout_teacher->addLayout(teacherBtnLayout);


        horizontalLayout_2->addLayout(verticalLayout_teacher);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        verticalLayout_admin = new QVBoxLayout();
        verticalLayout_admin->setObjectName("verticalLayout_admin");
        adminLabel = new QLabel(centralWidget);
        adminLabel->setObjectName("adminLabel");

        verticalLayout_admin->addWidget(adminLabel);

        adminBtnLayout = new QHBoxLayout();
        adminBtnLayout->setObjectName("adminBtnLayout");
        approveBtn = new QPushButton(centralWidget);
        approveBtn->setObjectName("approveBtn");

        adminBtnLayout->addWidget(approveBtn);

        rejectBtn = new QPushButton(centralWidget);
        rejectBtn->setObjectName("rejectBtn");

        adminBtnLayout->addWidget(rejectBtn);

        adminConsoleBtn = new QPushButton(centralWidget);
        adminConsoleBtn->setObjectName("adminConsoleBtn");

        adminBtnLayout->addWidget(adminConsoleBtn);


        verticalLayout_admin->addLayout(adminBtnLayout);


        horizontalLayout_2->addLayout(verticalLayout_admin);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_3);

        verticalLayout_student = new QVBoxLayout();
        verticalLayout_student->setObjectName("verticalLayout_student");
        studentLabel = new QLabel(centralWidget);
        studentLabel->setObjectName("studentLabel");

        verticalLayout_student->addWidget(studentLabel);

        studentBtnLayout = new QHBoxLayout();
        studentBtnLayout->setObjectName("studentBtnLayout");
        viewHomeworkBtn = new QPushButton(centralWidget);
        viewHomeworkBtn->setObjectName("viewHomeworkBtn");

        studentBtnLayout->addWidget(viewHomeworkBtn);

        interactBtn = new QPushButton(centralWidget);
        interactBtn->setObjectName("interactBtn");

        studentBtnLayout->addWidget(interactBtn);


        verticalLayout_student->addLayout(studentBtnLayout);


        horizontalLayout_2->addLayout(verticalLayout_student);


        verticalLayout->addLayout(horizontalLayout_2);

        courseTable = new QTableWidget(centralWidget);
        courseTable->setObjectName("courseTable");
        courseTable->setColumnCount(8);
        courseTable->setRowCount(0);

        verticalLayout->addWidget(courseTable);

        MainWindow->setCentralWidget(centralWidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\345\234\250\347\272\277\346\225\231\350\202\262\345\271\263\345\217\260", nullptr));
        welcomeLabel->setText(QCoreApplication::translate("MainWindow", "\346\254\242\350\277\216\344\275\277\347\224\250\345\234\250\347\272\277\346\225\231\350\202\262\345\271\263\345\217\260", nullptr));
        refreshBtn->setText(QCoreApplication::translate("MainWindow", "\345\210\267\346\226\260", nullptr));
        liveClassBtn->setText(QCoreApplication::translate("MainWindow", "\345\274\200\345\220\257\347\233\264\346\222\255\350\257\276\345\240\202", nullptr));
        watchLiveBtn->setText(QCoreApplication::translate("MainWindow", "\350\277\233\345\205\245\350\257\276\345\240\202\350\247\202\347\234\213\347\233\264\346\222\255", nullptr));
        logoutBtn->setText(QCoreApplication::translate("MainWindow", "\351\200\200\345\207\272\347\231\273\345\275\225", nullptr));
        teacherLabel->setText(QCoreApplication::translate("MainWindow", "\350\257\276\347\250\213\347\256\241\347\220\206", nullptr));
        createBtn->setText(QCoreApplication::translate("MainWindow", "\346\226\260\345\273\272\350\257\276\347\250\213", nullptr));
        editBtn->setText(QCoreApplication::translate("MainWindow", "\344\277\256\346\224\271", nullptr));
        deleteBtn->setText(QCoreApplication::translate("MainWindow", "\345\210\240\351\231\244", nullptr));
        correctHomeworkBtn->setText(QCoreApplication::translate("MainWindow", "\344\275\234\344\270\232\346\211\271\346\224\271", nullptr));
        manageHomeworkBtn->setText(QCoreApplication::translate("MainWindow", "\344\275\234\344\270\232\347\256\241\347\220\206", nullptr));
        adminLabel->setText(QCoreApplication::translate("MainWindow", "\345\256\241\346\240\270\347\256\241\347\220\206", nullptr));
        approveBtn->setText(QCoreApplication::translate("MainWindow", "\345\256\241\346\240\270\351\200\232\350\277\207", nullptr));
        rejectBtn->setText(QCoreApplication::translate("MainWindow", "\351\251\263\345\233\236", nullptr));
        adminConsoleBtn->setText(QCoreApplication::translate("MainWindow", "\347\256\241\347\220\206\346\216\247\345\210\266\345\217\260", nullptr));
        studentLabel->setText(QCoreApplication::translate("MainWindow", "\344\275\234\344\270\232\347\256\241\347\220\206", nullptr));
        viewHomeworkBtn->setText(QCoreApplication::translate("MainWindow", "\346\237\245\347\234\213\344\275\234\344\270\232", nullptr));
        interactBtn->setText(QCoreApplication::translate("MainWindow", "\344\272\222\345\212\250\346\250\241\345\235\227", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAIN_WINDOW_H
