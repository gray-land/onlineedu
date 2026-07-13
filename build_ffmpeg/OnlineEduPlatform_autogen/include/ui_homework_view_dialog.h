/********************************************************************************
** Form generated from reading UI file 'homework_view_dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HOMEWORK_VIEW_DIALOG_H
#define UI_HOMEWORK_VIEW_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_HomeworkViewDialog
{
public:
    QVBoxLayout *verticalLayout;
    QTableWidget *homeworkTable;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *closeBtn;

    void setupUi(QDialog *HomeworkViewDialog)
    {
        if (HomeworkViewDialog->objectName().isEmpty())
            HomeworkViewDialog->setObjectName("HomeworkViewDialog");
        HomeworkViewDialog->resize(700, 450);
        verticalLayout = new QVBoxLayout(HomeworkViewDialog);
        verticalLayout->setObjectName("verticalLayout");
        homeworkTable = new QTableWidget(HomeworkViewDialog);
        homeworkTable->setObjectName("homeworkTable");
        homeworkTable->setColumnCount(7);
        homeworkTable->setRowCount(0);

        verticalLayout->addWidget(homeworkTable);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        closeBtn = new QPushButton(HomeworkViewDialog);
        closeBtn->setObjectName("closeBtn");

        horizontalLayout->addWidget(closeBtn);


        verticalLayout->addLayout(horizontalLayout);


        retranslateUi(HomeworkViewDialog);

        QMetaObject::connectSlotsByName(HomeworkViewDialog);
    } // setupUi

    void retranslateUi(QDialog *HomeworkViewDialog)
    {
        HomeworkViewDialog->setWindowTitle(QCoreApplication::translate("HomeworkViewDialog", "\346\210\221\347\232\204\344\275\234\344\270\232", nullptr));
        closeBtn->setText(QCoreApplication::translate("HomeworkViewDialog", "\345\205\263\351\227\255", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HomeworkViewDialog: public Ui_HomeworkViewDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HOMEWORK_VIEW_DIALOG_H
