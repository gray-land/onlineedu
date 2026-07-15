/********************************************************************************
** Form generated from reading UI file 'student_mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STUDENT_MAINWINDOW_H
#define UI_STUDENT_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_StudentMainWindow
{
public:
    QWidget *centralWidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *statusLayout;
    QLabel *welcomeLabel;
    QSpacerItem *statusSpacer;
    QLabel *networkStatusLabel;
    QPushButton *logoutBtn;
    QHBoxLayout *toolbarLayout;
    QLabel *courseLabel;
    QPushButton *enterLiveBtn;
    QPushButton *watchReplayBtn;
    QSpacerItem *toolbarSpacer1;
    QLabel *homeworkLabel;
    QPushButton *homeworkManageBtn;
    QSpacerItem *toolbarSpacer2;
    QPushButton *refreshCourseBtn;
    QScrollArea *courseScrollArea;
    QWidget *scrollContent;
    QGridLayout *cardGridLayout;

    void setupUi(QMainWindow *StudentMainWindow)
    {
        if (StudentMainWindow->objectName().isEmpty())
            StudentMainWindow->setObjectName("StudentMainWindow");
        StudentMainWindow->resize(1000, 720);
        centralWidget = new QWidget(StudentMainWindow);
        centralWidget->setObjectName("centralWidget");
        verticalLayout = new QVBoxLayout(centralWidget);
        verticalLayout->setObjectName("verticalLayout");
        statusLayout = new QHBoxLayout();
        statusLayout->setObjectName("statusLayout");
        welcomeLabel = new QLabel(centralWidget);
        welcomeLabel->setObjectName("welcomeLabel");

        statusLayout->addWidget(welcomeLabel);

        statusSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        statusLayout->addItem(statusSpacer);

        networkStatusLabel = new QLabel(centralWidget);
        networkStatusLabel->setObjectName("networkStatusLabel");

        statusLayout->addWidget(networkStatusLabel);

        logoutBtn = new QPushButton(centralWidget);
        logoutBtn->setObjectName("logoutBtn");

        statusLayout->addWidget(logoutBtn);


        verticalLayout->addLayout(statusLayout);

        toolbarLayout = new QHBoxLayout();
        toolbarLayout->setObjectName("toolbarLayout");
        courseLabel = new QLabel(centralWidget);
        courseLabel->setObjectName("courseLabel");

        toolbarLayout->addWidget(courseLabel);

        enterLiveBtn = new QPushButton(centralWidget);
        enterLiveBtn->setObjectName("enterLiveBtn");

        toolbarLayout->addWidget(enterLiveBtn);

        watchReplayBtn = new QPushButton(centralWidget);
        watchReplayBtn->setObjectName("watchReplayBtn");

        toolbarLayout->addWidget(watchReplayBtn);

        toolbarSpacer1 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        toolbarLayout->addItem(toolbarSpacer1);

        homeworkLabel = new QLabel(centralWidget);
        homeworkLabel->setObjectName("homeworkLabel");

        toolbarLayout->addWidget(homeworkLabel);

        homeworkManageBtn = new QPushButton(centralWidget);
        homeworkManageBtn->setObjectName("homeworkManageBtn");

        toolbarLayout->addWidget(homeworkManageBtn);

        toolbarSpacer2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        toolbarLayout->addItem(toolbarSpacer2);

        refreshCourseBtn = new QPushButton(centralWidget);
        refreshCourseBtn->setObjectName("refreshCourseBtn");

        toolbarLayout->addWidget(refreshCourseBtn);


        verticalLayout->addLayout(toolbarLayout);

        courseScrollArea = new QScrollArea(centralWidget);
        courseScrollArea->setObjectName("courseScrollArea");
        courseScrollArea->setWidgetResizable(true);
        courseScrollArea->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
        scrollContent = new QWidget();
        scrollContent->setObjectName("scrollContent");
        scrollContent->setGeometry(QRect(0, 0, 980, 550));
        cardGridLayout = new QGridLayout(scrollContent);
        cardGridLayout->setObjectName("cardGridLayout");
        cardGridLayout->setHorizontalSpacing(16);
        cardGridLayout->setVerticalSpacing(16);
        courseScrollArea->setWidget(scrollContent);

        verticalLayout->addWidget(courseScrollArea);

        StudentMainWindow->setCentralWidget(centralWidget);

        retranslateUi(StudentMainWindow);

        QMetaObject::connectSlotsByName(StudentMainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *StudentMainWindow)
    {
        StudentMainWindow->setWindowTitle(QCoreApplication::translate("StudentMainWindow", "\345\234\250\347\272\277\346\225\231\350\202\262\345\271\263\345\217\260 - \345\255\246\347\224\237\347\253\257", nullptr));
        welcomeLabel->setText(QCoreApplication::translate("StudentMainWindow", "\346\254\242\350\277\216\344\275\277\347\224\250\345\234\250\347\272\277\346\225\231\350\202\262\345\271\263\345\217\260", nullptr));
        networkStatusLabel->setText(QCoreApplication::translate("StudentMainWindow", "\342\227\217 \346\234\252\350\277\236\346\216\245", nullptr));
        networkStatusLabel->setStyleSheet(QCoreApplication::translate("StudentMainWindow", "color: gray; font-size: 12px;", nullptr));
        logoutBtn->setText(QCoreApplication::translate("StudentMainWindow", "\351\200\200\345\207\272\347\231\273\345\275\225", nullptr));
        courseLabel->setText(QCoreApplication::translate("StudentMainWindow", "\346\210\221\347\232\204\350\257\276\347\250\213", nullptr));
        courseLabel->setStyleSheet(QCoreApplication::translate("StudentMainWindow", "font-size: 16px; font-weight: bold;", nullptr));
        enterLiveBtn->setText(QCoreApplication::translate("StudentMainWindow", "\350\277\233\345\205\245\350\257\276\345\240\202", nullptr));
        watchReplayBtn->setText(QCoreApplication::translate("StudentMainWindow", "\345\233\236\347\234\213\345\275\225\346\222\255", nullptr));
        homeworkLabel->setText(QCoreApplication::translate("StudentMainWindow", "\344\275\234\344\270\232\347\256\241\347\220\206", nullptr));
        homeworkManageBtn->setText(QCoreApplication::translate("StudentMainWindow", "\344\275\234\344\270\232\347\256\241\347\220\206", nullptr));
        refreshCourseBtn->setText(QCoreApplication::translate("StudentMainWindow", "\345\210\267\346\226\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class StudentMainWindow: public Ui_StudentMainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STUDENT_MAINWINDOW_H
