/********************************************************************************
** Form generated from reading UI file 'replay_dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REPLAY_DIALOG_H
#define UI_REPLAY_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>

QT_BEGIN_NAMESPACE

class Ui_ReplayDialog
{
public:

    void setupUi(QDialog *ReplayDialog)
    {
        if (ReplayDialog->objectName().isEmpty())
            ReplayDialog->setObjectName("ReplayDialog");
        ReplayDialog->resize(800, 600);

        retranslateUi(ReplayDialog);

        QMetaObject::connectSlotsByName(ReplayDialog);
    } // setupUi

    void retranslateUi(QDialog *ReplayDialog)
    {
        ReplayDialog->setWindowTitle(QCoreApplication::translate("ReplayDialog", "ReplayDialog", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ReplayDialog: public Ui_ReplayDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REPLAY_DIALOG_H
