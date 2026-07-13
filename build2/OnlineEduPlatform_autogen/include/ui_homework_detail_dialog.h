/********************************************************************************
** Form generated from reading UI file 'homework_detail_dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HOMEWORK_DETAIL_DIALOG_H
#define UI_HOMEWORK_DETAIL_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_HomeworkDetailDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *titleLabel;
    QHBoxLayout *horizontalLayout;
    QLabel *deadlineLabel;
    QLabel *allowLateLabel;
    QLabel *gradeModeLabel;
    QHBoxLayout *horizontalLayout_2;
    QLabel *submitCountLabel;
    QLabel *correctedCountLabel;
    QLabel *unsubmittedCountLabel;
    QLabel *label;
    QTextEdit *contentEdit;
    QLabel *label_2;
    QTableWidget *studentTable;
    QLabel *label_3;
    QListWidget *fileList;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *viewFileBtn;
    QPushButton *downloadBtn;
    QPushButton *downloadAllBtn;
    QPushButton *downloadAllStudentsBtn;
    QPushButton *closeBtn;

    void setupUi(QDialog *HomeworkDetailDialog)
    {
        if (HomeworkDetailDialog->objectName().isEmpty())
            HomeworkDetailDialog->setObjectName("HomeworkDetailDialog");
        HomeworkDetailDialog->resize(800, 650);
        verticalLayout = new QVBoxLayout(HomeworkDetailDialog);
        verticalLayout->setObjectName("verticalLayout");
        titleLabel = new QLabel(HomeworkDetailDialog);
        titleLabel->setObjectName("titleLabel");
        QFont font;
        font.setPointSize(14);
        font.setBold(true);
        titleLabel->setFont(font);

        verticalLayout->addWidget(titleLabel);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        deadlineLabel = new QLabel(HomeworkDetailDialog);
        deadlineLabel->setObjectName("deadlineLabel");

        horizontalLayout->addWidget(deadlineLabel);

        allowLateLabel = new QLabel(HomeworkDetailDialog);
        allowLateLabel->setObjectName("allowLateLabel");

        horizontalLayout->addWidget(allowLateLabel);

        gradeModeLabel = new QLabel(HomeworkDetailDialog);
        gradeModeLabel->setObjectName("gradeModeLabel");

        horizontalLayout->addWidget(gradeModeLabel);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        submitCountLabel = new QLabel(HomeworkDetailDialog);
        submitCountLabel->setObjectName("submitCountLabel");

        horizontalLayout_2->addWidget(submitCountLabel);

        correctedCountLabel = new QLabel(HomeworkDetailDialog);
        correctedCountLabel->setObjectName("correctedCountLabel");

        horizontalLayout_2->addWidget(correctedCountLabel);

        unsubmittedCountLabel = new QLabel(HomeworkDetailDialog);
        unsubmittedCountLabel->setObjectName("unsubmittedCountLabel");

        horizontalLayout_2->addWidget(unsubmittedCountLabel);


        verticalLayout->addLayout(horizontalLayout_2);

        label = new QLabel(HomeworkDetailDialog);
        label->setObjectName("label");

        verticalLayout->addWidget(label);

        contentEdit = new QTextEdit(HomeworkDetailDialog);
        contentEdit->setObjectName("contentEdit");
        contentEdit->setReadOnly(true);

        verticalLayout->addWidget(contentEdit);

        label_2 = new QLabel(HomeworkDetailDialog);
        label_2->setObjectName("label_2");

        verticalLayout->addWidget(label_2);

        studentTable = new QTableWidget(HomeworkDetailDialog);
        studentTable->setObjectName("studentTable");
        studentTable->setColumnCount(7);
        studentTable->setRowCount(0);

        verticalLayout->addWidget(studentTable);

        label_3 = new QLabel(HomeworkDetailDialog);
        label_3->setObjectName("label_3");

        verticalLayout->addWidget(label_3);

        fileList = new QListWidget(HomeworkDetailDialog);
        fileList->setObjectName("fileList");
        fileList->setMinimumHeight(100);

        verticalLayout->addWidget(fileList);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        viewFileBtn = new QPushButton(HomeworkDetailDialog);
        viewFileBtn->setObjectName("viewFileBtn");

        horizontalLayout_3->addWidget(viewFileBtn);

        downloadBtn = new QPushButton(HomeworkDetailDialog);
        downloadBtn->setObjectName("downloadBtn");

        horizontalLayout_3->addWidget(downloadBtn);

        downloadAllBtn = new QPushButton(HomeworkDetailDialog);
        downloadAllBtn->setObjectName("downloadAllBtn");

        horizontalLayout_3->addWidget(downloadAllBtn);

        downloadAllStudentsBtn = new QPushButton(HomeworkDetailDialog);
        downloadAllStudentsBtn->setObjectName("downloadAllStudentsBtn");

        horizontalLayout_3->addWidget(downloadAllStudentsBtn);

        closeBtn = new QPushButton(HomeworkDetailDialog);
        closeBtn->setObjectName("closeBtn");

        horizontalLayout_3->addWidget(closeBtn);


        verticalLayout->addLayout(horizontalLayout_3);


        retranslateUi(HomeworkDetailDialog);

        QMetaObject::connectSlotsByName(HomeworkDetailDialog);
    } // setupUi

    void retranslateUi(QDialog *HomeworkDetailDialog)
    {
        HomeworkDetailDialog->setWindowTitle(QCoreApplication::translate("HomeworkDetailDialog", "\344\275\234\344\270\232\350\257\246\346\203\205", nullptr));
        label->setText(QCoreApplication::translate("HomeworkDetailDialog", "\344\275\234\344\270\232\350\257\264\346\230\216", nullptr));
        label_2->setText(QCoreApplication::translate("HomeworkDetailDialog", "\345\255\246\347\224\237\346\217\220\344\272\244\345\210\227\350\241\250", nullptr));
        label_3->setText(QCoreApplication::translate("HomeworkDetailDialog", "\345\255\246\347\224\237\346\217\220\344\272\244\346\226\207\344\273\266", nullptr));
        viewFileBtn->setText(QCoreApplication::translate("HomeworkDetailDialog", "\346\237\245\347\234\213\346\226\207\344\273\266", nullptr));
        downloadBtn->setText(QCoreApplication::translate("HomeworkDetailDialog", "\344\270\213\350\275\275\346\226\207\344\273\266", nullptr));
        downloadAllBtn->setText(QCoreApplication::translate("HomeworkDetailDialog", "\344\270\213\350\275\275\350\257\245\345\255\246\347\224\237\345\205\250\351\203\250\346\226\207\344\273\266", nullptr));
        downloadAllStudentsBtn->setText(QCoreApplication::translate("HomeworkDetailDialog", "\346\211\271\351\207\217\344\270\213\350\275\275\346\211\200\346\234\211\345\255\246\347\224\237\346\226\207\344\273\266", nullptr));
        closeBtn->setText(QCoreApplication::translate("HomeworkDetailDialog", "\345\205\263\351\227\255", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HomeworkDetailDialog: public Ui_HomeworkDetailDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HOMEWORK_DETAIL_DIALOG_H
