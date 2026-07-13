/********************************************************************************
** Form generated from reading UI file 'homework_manage_dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HOMEWORK_MANAGE_DIALOG_H
#define UI_HOMEWORK_MANAGE_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_HomeworkManageDialog
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QPushButton *createBtn;
    QPushButton *publishBtn;
    QPushButton *editBtn;
    QPushButton *addFileBtn;
    QPushButton *withdrawBtn;
    QPushButton *viewDetailBtn;
    QPushButton *correctBtn;
    QPushButton *exportListBtn;
    QPushButton *batchRemindBtn;
    QPushButton *refreshBtn;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *allBtn;
    QPushButton *publishedBtn;
    QPushButton *withdrawnBtn;
    QTableWidget *homeworkTable;

    void setupUi(QDialog *HomeworkManageDialog)
    {
        if (HomeworkManageDialog->objectName().isEmpty())
            HomeworkManageDialog->setObjectName("HomeworkManageDialog");
        HomeworkManageDialog->resize(900, 600);
        verticalLayout = new QVBoxLayout(HomeworkManageDialog);
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        createBtn = new QPushButton(HomeworkManageDialog);
        createBtn->setObjectName("createBtn");

        horizontalLayout->addWidget(createBtn);

        publishBtn = new QPushButton(HomeworkManageDialog);
        publishBtn->setObjectName("publishBtn");

        horizontalLayout->addWidget(publishBtn);

        editBtn = new QPushButton(HomeworkManageDialog);
        editBtn->setObjectName("editBtn");

        horizontalLayout->addWidget(editBtn);

        addFileBtn = new QPushButton(HomeworkManageDialog);
        addFileBtn->setObjectName("addFileBtn");

        horizontalLayout->addWidget(addFileBtn);

        withdrawBtn = new QPushButton(HomeworkManageDialog);
        withdrawBtn->setObjectName("withdrawBtn");

        horizontalLayout->addWidget(withdrawBtn);

        viewDetailBtn = new QPushButton(HomeworkManageDialog);
        viewDetailBtn->setObjectName("viewDetailBtn");

        horizontalLayout->addWidget(viewDetailBtn);

        correctBtn = new QPushButton(HomeworkManageDialog);
        correctBtn->setObjectName("correctBtn");

        horizontalLayout->addWidget(correctBtn);

        exportListBtn = new QPushButton(HomeworkManageDialog);
        exportListBtn->setObjectName("exportListBtn");

        horizontalLayout->addWidget(exportListBtn);

        batchRemindBtn = new QPushButton(HomeworkManageDialog);
        batchRemindBtn->setObjectName("batchRemindBtn");

        horizontalLayout->addWidget(batchRemindBtn);

        refreshBtn = new QPushButton(HomeworkManageDialog);
        refreshBtn->setObjectName("refreshBtn");

        horizontalLayout->addWidget(refreshBtn);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        allBtn = new QPushButton(HomeworkManageDialog);
        allBtn->setObjectName("allBtn");

        horizontalLayout_2->addWidget(allBtn);

        publishedBtn = new QPushButton(HomeworkManageDialog);
        publishedBtn->setObjectName("publishedBtn");

        horizontalLayout_2->addWidget(publishedBtn);

        withdrawnBtn = new QPushButton(HomeworkManageDialog);
        withdrawnBtn->setObjectName("withdrawnBtn");

        horizontalLayout_2->addWidget(withdrawnBtn);


        verticalLayout->addLayout(horizontalLayout_2);

        homeworkTable = new QTableWidget(HomeworkManageDialog);
        homeworkTable->setObjectName("homeworkTable");
        homeworkTable->setColumnCount(10);
        homeworkTable->setRowCount(0);

        verticalLayout->addWidget(homeworkTable);


        retranslateUi(HomeworkManageDialog);

        QMetaObject::connectSlotsByName(HomeworkManageDialog);
    } // setupUi

    void retranslateUi(QDialog *HomeworkManageDialog)
    {
        HomeworkManageDialog->setWindowTitle(QCoreApplication::translate("HomeworkManageDialog", "\344\275\234\344\270\232\347\256\241\347\220\206", nullptr));
        createBtn->setText(QCoreApplication::translate("HomeworkManageDialog", "\346\226\260\345\273\272\344\275\234\344\270\232", nullptr));
        publishBtn->setText(QCoreApplication::translate("HomeworkManageDialog", "\345\217\221\345\270\203\344\275\234\344\270\232", nullptr));
        editBtn->setText(QCoreApplication::translate("HomeworkManageDialog", "\347\274\226\350\276\221\344\277\256\346\224\271", nullptr));
        addFileBtn->setText(QCoreApplication::translate("HomeworkManageDialog", "\350\277\275\345\212\240\351\231\204\344\273\266", nullptr));
        withdrawBtn->setText(QCoreApplication::translate("HomeworkManageDialog", "\346\222\244\345\233\236\344\275\234\345\272\237", nullptr));
        viewDetailBtn->setText(QCoreApplication::translate("HomeworkManageDialog", "\346\237\245\347\234\213\350\257\246\346\203\205", nullptr));
        correctBtn->setText(QCoreApplication::translate("HomeworkManageDialog", "\350\277\233\345\205\245\346\211\271\346\224\271", nullptr));
        exportListBtn->setText(QCoreApplication::translate("HomeworkManageDialog", "\345\257\274\345\207\272\346\234\252\346\217\220\344\272\244\345\220\215\345\215\225", nullptr));
        batchRemindBtn->setText(QCoreApplication::translate("HomeworkManageDialog", "\346\211\271\351\207\217\346\217\220\351\206\222", nullptr));
        refreshBtn->setText(QCoreApplication::translate("HomeworkManageDialog", "\345\210\267\346\226\260", nullptr));
        allBtn->setText(QCoreApplication::translate("HomeworkManageDialog", "\345\205\250\351\203\250", nullptr));
        publishedBtn->setText(QCoreApplication::translate("HomeworkManageDialog", "\345\267\262\345\217\221\345\270\203", nullptr));
        withdrawnBtn->setText(QCoreApplication::translate("HomeworkManageDialog", "\345\267\262\346\222\244\345\233\236", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HomeworkManageDialog: public Ui_HomeworkManageDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HOMEWORK_MANAGE_DIALOG_H
