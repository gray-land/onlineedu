/********************************************************************************
** Form generated from reading UI file 'homework_create_dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HOMEWORK_CREATE_DIALOG_H
#define UI_HOMEWORK_CREATE_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateTimeEdit>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_HomeworkCreateDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QComboBox *courseCombo;
    QLabel *label_2;
    QLineEdit *titleEdit;
    QLabel *label_3;
    QTextEdit *contentEdit;
    QLabel *label_4;
    QDateTimeEdit *deadlineDateTime;
    QHBoxLayout *horizontalLayout;
    QCheckBox *allowLateCheck;
    QLabel *label_5;
    QComboBox *gradeModeCombo;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_6;
    QPushButton *browseBtn;
    QPushButton *removeFileBtn;
    QListWidget *fileList;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *cancelBtn;
    QPushButton *submitBtn;
    QPushButton *publishBtn;

    void setupUi(QDialog *HomeworkCreateDialog)
    {
        if (HomeworkCreateDialog->objectName().isEmpty())
            HomeworkCreateDialog->setObjectName("HomeworkCreateDialog");
        HomeworkCreateDialog->resize(500, 550);
        verticalLayout = new QVBoxLayout(HomeworkCreateDialog);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(HomeworkCreateDialog);
        label->setObjectName("label");

        verticalLayout->addWidget(label);

        courseCombo = new QComboBox(HomeworkCreateDialog);
        courseCombo->setObjectName("courseCombo");

        verticalLayout->addWidget(courseCombo);

        label_2 = new QLabel(HomeworkCreateDialog);
        label_2->setObjectName("label_2");

        verticalLayout->addWidget(label_2);

        titleEdit = new QLineEdit(HomeworkCreateDialog);
        titleEdit->setObjectName("titleEdit");

        verticalLayout->addWidget(titleEdit);

        label_3 = new QLabel(HomeworkCreateDialog);
        label_3->setObjectName("label_3");

        verticalLayout->addWidget(label_3);

        contentEdit = new QTextEdit(HomeworkCreateDialog);
        contentEdit->setObjectName("contentEdit");

        verticalLayout->addWidget(contentEdit);

        label_4 = new QLabel(HomeworkCreateDialog);
        label_4->setObjectName("label_4");

        verticalLayout->addWidget(label_4);

        deadlineDateTime = new QDateTimeEdit(HomeworkCreateDialog);
        deadlineDateTime->setObjectName("deadlineDateTime");
        deadlineDateTime->setCalendarPopup(true);

        verticalLayout->addWidget(deadlineDateTime);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        allowLateCheck = new QCheckBox(HomeworkCreateDialog);
        allowLateCheck->setObjectName("allowLateCheck");

        horizontalLayout->addWidget(allowLateCheck);

        label_5 = new QLabel(HomeworkCreateDialog);
        label_5->setObjectName("label_5");

        horizontalLayout->addWidget(label_5);

        gradeModeCombo = new QComboBox(HomeworkCreateDialog);
        gradeModeCombo->setObjectName("gradeModeCombo");

        horizontalLayout->addWidget(gradeModeCombo);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label_6 = new QLabel(HomeworkCreateDialog);
        label_6->setObjectName("label_6");

        horizontalLayout_2->addWidget(label_6);

        browseBtn = new QPushButton(HomeworkCreateDialog);
        browseBtn->setObjectName("browseBtn");

        horizontalLayout_2->addWidget(browseBtn);

        removeFileBtn = new QPushButton(HomeworkCreateDialog);
        removeFileBtn->setObjectName("removeFileBtn");

        horizontalLayout_2->addWidget(removeFileBtn);


        verticalLayout->addLayout(horizontalLayout_2);

        fileList = new QListWidget(HomeworkCreateDialog);
        fileList->setObjectName("fileList");
        fileList->setMinimumHeight(80);

        verticalLayout->addWidget(fileList);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        cancelBtn = new QPushButton(HomeworkCreateDialog);
        cancelBtn->setObjectName("cancelBtn");

        horizontalLayout_3->addWidget(cancelBtn);

        submitBtn = new QPushButton(HomeworkCreateDialog);
        submitBtn->setObjectName("submitBtn");

        horizontalLayout_3->addWidget(submitBtn);

        publishBtn = new QPushButton(HomeworkCreateDialog);
        publishBtn->setObjectName("publishBtn");

        horizontalLayout_3->addWidget(publishBtn);


        verticalLayout->addLayout(horizontalLayout_3);


        retranslateUi(HomeworkCreateDialog);

        QMetaObject::connectSlotsByName(HomeworkCreateDialog);
    } // setupUi

    void retranslateUi(QDialog *HomeworkCreateDialog)
    {
        HomeworkCreateDialog->setWindowTitle(QCoreApplication::translate("HomeworkCreateDialog", "\346\226\260\345\273\272\344\275\234\344\270\232", nullptr));
        label->setText(QCoreApplication::translate("HomeworkCreateDialog", "\351\200\211\346\213\251\350\257\276\347\250\213", nullptr));
        label_2->setText(QCoreApplication::translate("HomeworkCreateDialog", "\344\275\234\344\270\232\346\240\207\351\242\230", nullptr));
        label_3->setText(QCoreApplication::translate("HomeworkCreateDialog", "\344\275\234\344\270\232\350\257\264\346\230\216", nullptr));
        label_4->setText(QCoreApplication::translate("HomeworkCreateDialog", "\346\210\252\346\255\242\346\227\266\351\227\264", nullptr));
        deadlineDateTime->setDisplayFormat(QCoreApplication::translate("HomeworkCreateDialog", "yyyy-MM-dd HH:mm:ss", nullptr));
        allowLateCheck->setText(QCoreApplication::translate("HomeworkCreateDialog", "\345\205\201\350\256\270\351\200\276\346\234\237\350\277\237\344\272\244", nullptr));
        label_5->setText(QCoreApplication::translate("HomeworkCreateDialog", "\346\211\271\346\224\271\346\250\241\345\274\217", nullptr));
        label_6->setText(QCoreApplication::translate("HomeworkCreateDialog", "\351\231\204\344\273\266\346\226\207\344\273\266", nullptr));
        browseBtn->setText(QCoreApplication::translate("HomeworkCreateDialog", "\346\265\217\350\247\210...", nullptr));
        removeFileBtn->setText(QCoreApplication::translate("HomeworkCreateDialog", "\347\247\273\351\231\244", nullptr));
        cancelBtn->setText(QCoreApplication::translate("HomeworkCreateDialog", "\345\217\226\346\266\210", nullptr));
        submitBtn->setText(QCoreApplication::translate("HomeworkCreateDialog", "\344\277\235\345\255\230\350\215\211\347\250\277", nullptr));
        publishBtn->setText(QCoreApplication::translate("HomeworkCreateDialog", "\345\217\221\345\270\203\344\275\234\344\270\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HomeworkCreateDialog: public Ui_HomeworkCreateDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HOMEWORK_CREATE_DIALOG_H
