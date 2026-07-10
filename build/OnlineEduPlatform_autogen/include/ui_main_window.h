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
    QHBoxLayout *horizontalLayout_2;
    QPushButton *createBtn;
    QPushButton *editBtn;
    QPushButton *deleteBtn;
    QPushButton *approveBtn;
    QPushButton *rejectBtn;
    QPushButton *submitHomeworkBtn;
    QPushButton *correctHomeworkBtn;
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


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        createBtn = new QPushButton(centralWidget);
        createBtn->setObjectName("createBtn");

        horizontalLayout_2->addWidget(createBtn);

        editBtn = new QPushButton(centralWidget);
        editBtn->setObjectName("editBtn");

        horizontalLayout_2->addWidget(editBtn);

        deleteBtn = new QPushButton(centralWidget);
        deleteBtn->setObjectName("deleteBtn");

        horizontalLayout_2->addWidget(deleteBtn);

        approveBtn = new QPushButton(centralWidget);
        approveBtn->setObjectName("approveBtn");

        horizontalLayout_2->addWidget(approveBtn);

        rejectBtn = new QPushButton(centralWidget);
        rejectBtn->setObjectName("rejectBtn");

        horizontalLayout_2->addWidget(rejectBtn);

        submitHomeworkBtn = new QPushButton(centralWidget);
        submitHomeworkBtn->setObjectName("submitHomeworkBtn");

        horizontalLayout_2->addWidget(submitHomeworkBtn);

        correctHomeworkBtn = new QPushButton(centralWidget);
        correctHomeworkBtn->setObjectName("correctHomeworkBtn");

        horizontalLayout_2->addWidget(correctHomeworkBtn);


        verticalLayout->addLayout(horizontalLayout_2);

        courseTable = new QTableWidget(centralWidget);
        courseTable->setObjectName("courseTable");
        courseTable->setColumnCount(7);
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
        createBtn->setText(QCoreApplication::translate("MainWindow", "\346\226\260\345\273\272\350\257\276\347\250\213", nullptr));
        editBtn->setText(QCoreApplication::translate("MainWindow", "\344\277\256\346\224\271", nullptr));
        deleteBtn->setText(QCoreApplication::translate("MainWindow", "\345\210\240\351\231\244", nullptr));
        approveBtn->setText(QCoreApplication::translate("MainWindow", "\345\256\241\346\240\270\351\200\232\350\277\207", nullptr));
        rejectBtn->setText(QCoreApplication::translate("MainWindow", "\351\251\263\345\233\236", nullptr));
        submitHomeworkBtn->setText(QCoreApplication::translate("MainWindow", "\346\217\220\344\272\244\344\275\234\344\270\232", nullptr));
        correctHomeworkBtn->setText(QCoreApplication::translate("MainWindow", "\344\275\234\344\270\232\346\211\271\346\224\271", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAIN_WINDOW_H
