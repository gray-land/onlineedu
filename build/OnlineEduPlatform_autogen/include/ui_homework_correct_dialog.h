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
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_HomeworkCorrectDialog
{
public:
    QVBoxLayout *verticalLayout;
    QTableWidget *homeworkTable;
    QHBoxLayout *horizontalLayout;
    QPushButton *openFileBtn;
    QLabel *label;
    QSpinBox *scoreSpin;
    QLabel *label_2;
    QLineEdit *commentEdit;
    QPushButton *submitBtn;
    QPushButton *closeBtn;

    void setupUi(QDialog *HomeworkCorrectDialog)
    {
        if (HomeworkCorrectDialog->objectName().isEmpty())
            HomeworkCorrectDialog->setObjectName("HomeworkCorrectDialog");
        HomeworkCorrectDialog->resize(800, 500);
        verticalLayout = new QVBoxLayout(HomeworkCorrectDialog);
        verticalLayout->setObjectName("verticalLayout");
        homeworkTable = new QTableWidget(HomeworkCorrectDialog);
        homeworkTable->setObjectName("homeworkTable");
        homeworkTable->setColumnCount(8);
        homeworkTable->setRowCount(0);

        verticalLayout->addWidget(homeworkTable);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        openFileBtn = new QPushButton(HomeworkCorrectDialog);
        openFileBtn->setObjectName("openFileBtn");

        horizontalLayout->addWidget(openFileBtn);

        label = new QLabel(HomeworkCorrectDialog);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        scoreSpin = new QSpinBox(HomeworkCorrectDialog);
        scoreSpin->setObjectName("scoreSpin");
        scoreSpin->setMinimum(0);
        scoreSpin->setMaximum(100);

        horizontalLayout->addWidget(scoreSpin);

        label_2 = new QLabel(HomeworkCorrectDialog);
        label_2->setObjectName("label_2");

        horizontalLayout->addWidget(label_2);

        commentEdit = new QLineEdit(HomeworkCorrectDialog);
        commentEdit->setObjectName("commentEdit");

        horizontalLayout->addWidget(commentEdit);

        submitBtn = new QPushButton(HomeworkCorrectDialog);
        submitBtn->setObjectName("submitBtn");

        horizontalLayout->addWidget(submitBtn);

        closeBtn = new QPushButton(HomeworkCorrectDialog);
        closeBtn->setObjectName("closeBtn");

        horizontalLayout->addWidget(closeBtn);


        verticalLayout->addLayout(horizontalLayout);


        retranslateUi(HomeworkCorrectDialog);

        QMetaObject::connectSlotsByName(HomeworkCorrectDialog);
    } // setupUi

    void retranslateUi(QDialog *HomeworkCorrectDialog)
    {
        HomeworkCorrectDialog->setWindowTitle(QCoreApplication::translate("HomeworkCorrectDialog", "\344\275\234\344\270\232\346\211\271\346\224\271", nullptr));
        openFileBtn->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\346\211\223\345\274\200\351\231\204\344\273\266", nullptr));
        label->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\345\210\206\346\225\260", nullptr));
        label_2->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\350\257\204\350\257\255", nullptr));
        commentEdit->setPlaceholderText(QCoreApplication::translate("HomeworkCorrectDialog", "\350\276\223\345\205\245\350\257\204\350\257\255...", nullptr));
        submitBtn->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\346\217\220\344\272\244\350\257\204\345\210\206", nullptr));
        closeBtn->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\345\205\263\351\227\255", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HomeworkCorrectDialog: public Ui_HomeworkCorrectDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HOMEWORK_CORRECT_DIALOG_H
