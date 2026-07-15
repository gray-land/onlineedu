/********************************************************************************
** Form generated from reading UI file 'student_homework_overview_dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STUDENT_HOMEWORK_OVERVIEW_DIALOG_H
#define UI_STUDENT_HOMEWORK_OVERVIEW_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_StudentHomeworkOverviewDialog
{
public:
    QVBoxLayout *verticalLayout;
    QTabWidget *tabWidget;
    QWidget *pendingTab;
    QVBoxLayout *verticalLayout_2;
    QTableWidget *pendingTable;
    QHBoxLayout *horizontalLayout;
    QPushButton *viewDetailBtn;
    QPushButton *submitBtn;
    QPushButton *resubmitBtn;
    QSpacerItem *horizontalSpacer;
    QWidget *submittedTab;
    QVBoxLayout *verticalLayout_3;
    QTableWidget *submittedTable;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *viewSubmittedDetailBtn;
    QPushButton *resubmitSubmittedBtn;
    QSpacerItem *horizontalSpacer_3;
    QWidget *correctedTab;
    QVBoxLayout *verticalLayout_4;
    QTableWidget *correctedTable;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *viewCorrectedDetailBtn;
    QSpacerItem *horizontalSpacer_4;
    QHBoxLayout *horizontalLayout_2;
    QLabel *networkStatusLabel;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *refreshBtn;
    QPushButton *closeBtn;

    void setupUi(QDialog *StudentHomeworkOverviewDialog)
    {
        if (StudentHomeworkOverviewDialog->objectName().isEmpty())
            StudentHomeworkOverviewDialog->setObjectName("StudentHomeworkOverviewDialog");
        StudentHomeworkOverviewDialog->resize(900, 600);
        verticalLayout = new QVBoxLayout(StudentHomeworkOverviewDialog);
        verticalLayout->setObjectName("verticalLayout");
        tabWidget = new QTabWidget(StudentHomeworkOverviewDialog);
        tabWidget->setObjectName("tabWidget");
        pendingTab = new QWidget();
        pendingTab->setObjectName("pendingTab");
        verticalLayout_2 = new QVBoxLayout(pendingTab);
        verticalLayout_2->setObjectName("verticalLayout_2");
        pendingTable = new QTableWidget(pendingTab);
        pendingTable->setObjectName("pendingTable");
        pendingTable->setColumnCount(6);
        pendingTable->setRowCount(0);
        pendingTable->setSelectionMode(QAbstractItemView::SingleSelection);
        pendingTable->setSelectionBehavior(QAbstractItemView::SelectRows);

        verticalLayout_2->addWidget(pendingTable);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        viewDetailBtn = new QPushButton(pendingTab);
        viewDetailBtn->setObjectName("viewDetailBtn");

        horizontalLayout->addWidget(viewDetailBtn);

        submitBtn = new QPushButton(pendingTab);
        submitBtn->setObjectName("submitBtn");

        horizontalLayout->addWidget(submitBtn);

        resubmitBtn = new QPushButton(pendingTab);
        resubmitBtn->setObjectName("resubmitBtn");

        horizontalLayout->addWidget(resubmitBtn);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        verticalLayout_2->addLayout(horizontalLayout);

        tabWidget->addTab(pendingTab, QString());
        submittedTab = new QWidget();
        submittedTab->setObjectName("submittedTab");
        verticalLayout_3 = new QVBoxLayout(submittedTab);
        verticalLayout_3->setObjectName("verticalLayout_3");
        submittedTable = new QTableWidget(submittedTab);
        submittedTable->setObjectName("submittedTable");
        submittedTable->setColumnCount(6);
        submittedTable->setRowCount(0);
        submittedTable->setSelectionMode(QAbstractItemView::SingleSelection);
        submittedTable->setSelectionBehavior(QAbstractItemView::SelectRows);

        verticalLayout_3->addWidget(submittedTable);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        viewSubmittedDetailBtn = new QPushButton(submittedTab);
        viewSubmittedDetailBtn->setObjectName("viewSubmittedDetailBtn");

        horizontalLayout_3->addWidget(viewSubmittedDetailBtn);

        resubmitSubmittedBtn = new QPushButton(submittedTab);
        resubmitSubmittedBtn->setObjectName("resubmitSubmittedBtn");

        horizontalLayout_3->addWidget(resubmitSubmittedBtn);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_3);


        verticalLayout_3->addLayout(horizontalLayout_3);

        tabWidget->addTab(submittedTab, QString());
        correctedTab = new QWidget();
        correctedTab->setObjectName("correctedTab");
        verticalLayout_4 = new QVBoxLayout(correctedTab);
        verticalLayout_4->setObjectName("verticalLayout_4");
        correctedTable = new QTableWidget(correctedTab);
        correctedTable->setObjectName("correctedTable");
        correctedTable->setColumnCount(8);
        correctedTable->setRowCount(0);
        correctedTable->setSelectionMode(QAbstractItemView::SingleSelection);
        correctedTable->setSelectionBehavior(QAbstractItemView::SelectRows);

        verticalLayout_4->addWidget(correctedTable);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        viewCorrectedDetailBtn = new QPushButton(correctedTab);
        viewCorrectedDetailBtn->setObjectName("viewCorrectedDetailBtn");

        horizontalLayout_4->addWidget(viewCorrectedDetailBtn);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_4);


        verticalLayout_4->addLayout(horizontalLayout_4);

        tabWidget->addTab(correctedTab, QString());

        verticalLayout->addWidget(tabWidget);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        networkStatusLabel = new QLabel(StudentHomeworkOverviewDialog);
        networkStatusLabel->setObjectName("networkStatusLabel");
        networkStatusLabel->setStyleSheet(QString::fromUtf8("color: green;"));

        horizontalLayout_2->addWidget(networkStatusLabel);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_5);

        refreshBtn = new QPushButton(StudentHomeworkOverviewDialog);
        refreshBtn->setObjectName("refreshBtn");

        horizontalLayout_2->addWidget(refreshBtn);

        closeBtn = new QPushButton(StudentHomeworkOverviewDialog);
        closeBtn->setObjectName("closeBtn");

        horizontalLayout_2->addWidget(closeBtn);


        verticalLayout->addLayout(horizontalLayout_2);


        retranslateUi(StudentHomeworkOverviewDialog);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(StudentHomeworkOverviewDialog);
    } // setupUi

    void retranslateUi(QDialog *StudentHomeworkOverviewDialog)
    {
        StudentHomeworkOverviewDialog->setWindowTitle(QCoreApplication::translate("StudentHomeworkOverviewDialog", "\346\210\221\347\232\204\344\275\234\344\270\232", nullptr));
        viewDetailBtn->setText(QCoreApplication::translate("StudentHomeworkOverviewDialog", "\346\237\245\347\234\213\350\257\246\346\203\205", nullptr));
        submitBtn->setText(QCoreApplication::translate("StudentHomeworkOverviewDialog", "\346\217\220\344\272\244\344\275\234\344\270\232", nullptr));
        resubmitBtn->setText(QCoreApplication::translate("StudentHomeworkOverviewDialog", "\351\207\215\346\226\260\346\217\220\344\272\244", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(pendingTab), QCoreApplication::translate("StudentHomeworkOverviewDialog", "\345\276\205\346\217\220\344\272\244", nullptr));
        viewSubmittedDetailBtn->setText(QCoreApplication::translate("StudentHomeworkOverviewDialog", "\346\237\245\347\234\213\350\257\246\346\203\205", nullptr));
        resubmitSubmittedBtn->setText(QCoreApplication::translate("StudentHomeworkOverviewDialog", "\351\207\215\346\226\260\346\217\220\344\272\244", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(submittedTab), QCoreApplication::translate("StudentHomeworkOverviewDialog", "\345\276\205\346\211\271\346\224\271", nullptr));
        viewCorrectedDetailBtn->setText(QCoreApplication::translate("StudentHomeworkOverviewDialog", "\346\237\245\347\234\213\346\211\271\346\224\271\347\273\223\346\236\234", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(correctedTab), QCoreApplication::translate("StudentHomeworkOverviewDialog", "\345\267\262\346\211\271\346\224\271\345\275\222\346\241\243", nullptr));
        networkStatusLabel->setText(QString());
        refreshBtn->setText(QCoreApplication::translate("StudentHomeworkOverviewDialog", "\345\210\267\346\226\260", nullptr));
        closeBtn->setText(QCoreApplication::translate("StudentHomeworkOverviewDialog", "\345\205\263\351\227\255", nullptr));
    } // retranslateUi

};

namespace Ui {
    class StudentHomeworkOverviewDialog: public Ui_StudentHomeworkOverviewDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STUDENT_HOMEWORK_OVERVIEW_DIALOG_H
