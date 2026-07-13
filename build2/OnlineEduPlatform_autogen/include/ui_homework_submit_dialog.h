/********************************************************************************
** Form generated from reading UI file 'homework_submit_dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HOMEWORK_SUBMIT_DIALOG_H
#define UI_HOMEWORK_SUBMIT_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_HomeworkSubmitDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QComboBox *courseCombo;
    QLabel *label_2;
    QLineEdit *titleEdit;
    QLabel *label_3;
    QTextEdit *contentEdit;
    QHBoxLayout *horizontalLayout;
    QLabel *label_4;
    QLineEdit *filePathEdit;
    QPushButton *browseBtn;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *cancelBtn;
    QPushButton *submitBtn;

    void setupUi(QDialog *HomeworkSubmitDialog)
    {
        if (HomeworkSubmitDialog->objectName().isEmpty())
            HomeworkSubmitDialog->setObjectName("HomeworkSubmitDialog");
        HomeworkSubmitDialog->resize(450, 400);
        verticalLayout = new QVBoxLayout(HomeworkSubmitDialog);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(HomeworkSubmitDialog);
        label->setObjectName("label");

        verticalLayout->addWidget(label);

        courseCombo = new QComboBox(HomeworkSubmitDialog);
        courseCombo->setObjectName("courseCombo");

        verticalLayout->addWidget(courseCombo);

        label_2 = new QLabel(HomeworkSubmitDialog);
        label_2->setObjectName("label_2");

        verticalLayout->addWidget(label_2);

        titleEdit = new QLineEdit(HomeworkSubmitDialog);
        titleEdit->setObjectName("titleEdit");

        verticalLayout->addWidget(titleEdit);

        label_3 = new QLabel(HomeworkSubmitDialog);
        label_3->setObjectName("label_3");

        verticalLayout->addWidget(label_3);

        contentEdit = new QTextEdit(HomeworkSubmitDialog);
        contentEdit->setObjectName("contentEdit");

        verticalLayout->addWidget(contentEdit);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label_4 = new QLabel(HomeworkSubmitDialog);
        label_4->setObjectName("label_4");

        horizontalLayout->addWidget(label_4);

        filePathEdit = new QLineEdit(HomeworkSubmitDialog);
        filePathEdit->setObjectName("filePathEdit");
        filePathEdit->setReadOnly(true);

        horizontalLayout->addWidget(filePathEdit);

        browseBtn = new QPushButton(HomeworkSubmitDialog);
        browseBtn->setObjectName("browseBtn");

        horizontalLayout->addWidget(browseBtn);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        cancelBtn = new QPushButton(HomeworkSubmitDialog);
        cancelBtn->setObjectName("cancelBtn");

        horizontalLayout_2->addWidget(cancelBtn);

        submitBtn = new QPushButton(HomeworkSubmitDialog);
        submitBtn->setObjectName("submitBtn");

        horizontalLayout_2->addWidget(submitBtn);


        verticalLayout->addLayout(horizontalLayout_2);


        retranslateUi(HomeworkSubmitDialog);

        QMetaObject::connectSlotsByName(HomeworkSubmitDialog);
    } // setupUi

    void retranslateUi(QDialog *HomeworkSubmitDialog)
    {
        HomeworkSubmitDialog->setWindowTitle(QCoreApplication::translate("HomeworkSubmitDialog", "\346\217\220\344\272\244\344\275\234\344\270\232", nullptr));
        label->setText(QCoreApplication::translate("HomeworkSubmitDialog", "\351\200\211\346\213\251\350\257\276\347\250\213", nullptr));
        label_2->setText(QCoreApplication::translate("HomeworkSubmitDialog", "\344\275\234\344\270\232\346\240\207\351\242\230", nullptr));
        label_3->setText(QCoreApplication::translate("HomeworkSubmitDialog", "\344\275\234\344\270\232\345\206\205\345\256\271", nullptr));
        label_4->setText(QCoreApplication::translate("HomeworkSubmitDialog", "\351\231\204\344\273\266\346\226\207\344\273\266", nullptr));
        browseBtn->setText(QCoreApplication::translate("HomeworkSubmitDialog", "\346\265\217\350\247\210...", nullptr));
        cancelBtn->setText(QCoreApplication::translate("HomeworkSubmitDialog", "\345\217\226\346\266\210", nullptr));
        submitBtn->setText(QCoreApplication::translate("HomeworkSubmitDialog", "\346\217\220\344\272\244\344\275\234\344\270\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HomeworkSubmitDialog: public Ui_HomeworkSubmitDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HOMEWORK_SUBMIT_DIALOG_H
