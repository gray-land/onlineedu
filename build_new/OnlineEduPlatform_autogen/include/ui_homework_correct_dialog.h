/********************************************************************************
** Form generated from reading UI file 'homework_correct_dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HOMEWORK_CORRECT_DIALOG_H
#define UI_HOMEWORK_CORRECT_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_HomeworkCorrectDialog
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QPushButton *allBtn;
    QPushButton *pendingBtn;
    QPushButton *correctedBtn;
    QPushButton *lateBtn;
    QTableWidget *homeworkTable;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *openFileBtn;
    QLabel *label;
    QSpinBox *scoreSpin;
    QLabel *label_2;
    QComboBox *gradeLevelCombo;
    QLabel *label_3;
    QTextEdit *commentEdit;
    QPushButton *uploadCorrectionBtn;
    QPushButton *submitBtn;
    QPushButton *batchCorrectBtn;
    QPushButton *closeBtn;

    void setupUi(QDialog *HomeworkCorrectDialog)
    {
        if (HomeworkCorrectDialog->objectName().isEmpty())
            HomeworkCorrectDialog->setObjectName("HomeworkCorrectDialog");
        HomeworkCorrectDialog->resize(1000, 600);
        verticalLayout = new QVBoxLayout(HomeworkCorrectDialog);
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        allBtn = new QPushButton(HomeworkCorrectDialog);
        allBtn->setObjectName("allBtn");

        horizontalLayout->addWidget(allBtn);

        pendingBtn = new QPushButton(HomeworkCorrectDialog);
        pendingBtn->setObjectName("pendingBtn");

        horizontalLayout->addWidget(pendingBtn);

        correctedBtn = new QPushButton(HomeworkCorrectDialog);
        correctedBtn->setObjectName("correctedBtn");

        horizontalLayout->addWidget(correctedBtn);

        lateBtn = new QPushButton(HomeworkCorrectDialog);
        lateBtn->setObjectName("lateBtn");

        horizontalLayout->addWidget(lateBtn);


        verticalLayout->addLayout(horizontalLayout);

        homeworkTable = new QTableWidget(HomeworkCorrectDialog);
        homeworkTable->setObjectName("homeworkTable");
        homeworkTable->setColumnCount(10);
        homeworkTable->setRowCount(0);

        verticalLayout->addWidget(homeworkTable);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        openFileBtn = new QPushButton(HomeworkCorrectDialog);
        openFileBtn->setObjectName("openFileBtn");

        horizontalLayout_2->addWidget(openFileBtn);

        label = new QLabel(HomeworkCorrectDialog);
        label->setObjectName("label");

        horizontalLayout_2->addWidget(label);

        scoreSpin = new QSpinBox(HomeworkCorrectDialog);
        scoreSpin->setObjectName("scoreSpin");
        scoreSpin->setMinimum(0);
        scoreSpin->setMaximum(100);

        horizontalLayout_2->addWidget(scoreSpin);

        label_2 = new QLabel(HomeworkCorrectDialog);
        label_2->setObjectName("label_2");

        horizontalLayout_2->addWidget(label_2);

        gradeLevelCombo = new QComboBox(HomeworkCorrectDialog);
        gradeLevelCombo->setObjectName("gradeLevelCombo");

        horizontalLayout_2->addWidget(gradeLevelCombo);

        label_3 = new QLabel(HomeworkCorrectDialog);
        label_3->setObjectName("label_3");

        horizontalLayout_2->addWidget(label_3);

        commentEdit = new QTextEdit(HomeworkCorrectDialog);
        commentEdit->setObjectName("commentEdit");
        commentEdit->setMinimumWidth(200);

        horizontalLayout_2->addWidget(commentEdit);

        uploadCorrectionBtn = new QPushButton(HomeworkCorrectDialog);
        uploadCorrectionBtn->setObjectName("uploadCorrectionBtn");

        horizontalLayout_2->addWidget(uploadCorrectionBtn);

        submitBtn = new QPushButton(HomeworkCorrectDialog);
        submitBtn->setObjectName("submitBtn");

        horizontalLayout_2->addWidget(submitBtn);

        batchCorrectBtn = new QPushButton(HomeworkCorrectDialog);
        batchCorrectBtn->setObjectName("batchCorrectBtn");

        horizontalLayout_2->addWidget(batchCorrectBtn);

        closeBtn = new QPushButton(HomeworkCorrectDialog);
        closeBtn->setObjectName("closeBtn");

        horizontalLayout_2->addWidget(closeBtn);


        verticalLayout->addLayout(horizontalLayout_2);


        retranslateUi(HomeworkCorrectDialog);

        QMetaObject::connectSlotsByName(HomeworkCorrectDialog);
    } // setupUi

    void retranslateUi(QDialog *HomeworkCorrectDialog)
    {
        HomeworkCorrectDialog->setWindowTitle(QCoreApplication::translate("HomeworkCorrectDialog", "\344\275\234\344\270\232\346\211\271\346\224\271", nullptr));
        allBtn->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\345\205\250\351\203\250", nullptr));
        pendingBtn->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\345\276\205\346\211\271\346\224\271", nullptr));
        correctedBtn->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\345\267\262\346\211\271\346\224\271", nullptr));
        lateBtn->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\350\277\237\344\272\244\344\275\234\344\270\232", nullptr));
        openFileBtn->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\346\237\245\347\234\213\351\231\204\344\273\266", nullptr));
        label->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\345\210\206\346\225\260", nullptr));
        label_2->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\347\255\211\347\272\247", nullptr));
        label_3->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\350\257\204\350\257\255", nullptr));
        uploadCorrectionBtn->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\344\270\212\344\274\240\346\211\271\346\263\250", nullptr));
        submitBtn->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\346\217\220\344\272\244\350\257\204\345\210\206", nullptr));
        batchCorrectBtn->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\346\211\271\351\207\217\346\211\271\346\224\271", nullptr));
        closeBtn->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\345\205\263\351\227\255", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HomeworkCorrectDialog: public Ui_HomeworkCorrectDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HOMEWORK_CORRECT_DIALOG_H
