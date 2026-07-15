/********************************************************************************
** Form generated from reading UI file 'interact_dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_INTERACT_DIALOG_H
#define UI_INTERACT_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_InteractDialog
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *danmuInput;
    QPushButton *sendDanmuBtn;
    QPushButton *connectBtn;
    QPushButton *disconnectBtn;
    QWidget *qmlContainer;
    QVBoxLayout *verticalLayout_2;
    QPlainTextEdit *danmuLog;

    void setupUi(QDialog *InteractDialog)
    {
        if (InteractDialog->objectName().isEmpty())
            InteractDialog->setObjectName("InteractDialog");
        InteractDialog->resize(900, 650);
        verticalLayout = new QVBoxLayout(InteractDialog);
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(InteractDialog);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        danmuInput = new QLineEdit(InteractDialog);
        danmuInput->setObjectName("danmuInput");

        horizontalLayout->addWidget(danmuInput);

        sendDanmuBtn = new QPushButton(InteractDialog);
        sendDanmuBtn->setObjectName("sendDanmuBtn");

        horizontalLayout->addWidget(sendDanmuBtn);

        connectBtn = new QPushButton(InteractDialog);
        connectBtn->setObjectName("connectBtn");

        horizontalLayout->addWidget(connectBtn);

        disconnectBtn = new QPushButton(InteractDialog);
        disconnectBtn->setObjectName("disconnectBtn");
        disconnectBtn->setEnabled(false);

        horizontalLayout->addWidget(disconnectBtn);


        verticalLayout->addLayout(horizontalLayout);

        qmlContainer = new QWidget(InteractDialog);
        qmlContainer->setObjectName("qmlContainer");
        verticalLayout_2 = new QVBoxLayout(qmlContainer);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);

        verticalLayout->addWidget(qmlContainer);

        danmuLog = new QPlainTextEdit(InteractDialog);
        danmuLog->setObjectName("danmuLog");
        danmuLog->setReadOnly(true);
        danmuLog->setMaximumHeight(60);

        verticalLayout->addWidget(danmuLog);


        retranslateUi(InteractDialog);

        QMetaObject::connectSlotsByName(InteractDialog);
    } // setupUi

    void retranslateUi(QDialog *InteractDialog)
    {
        InteractDialog->setWindowTitle(QCoreApplication::translate("InteractDialog", "\344\272\222\345\212\250\346\250\241\345\235\227 - \347\231\275\346\235\277+\345\274\271\345\271\225", nullptr));
        label->setText(QCoreApplication::translate("InteractDialog", "\345\274\271\345\271\225\350\276\223\345\205\245:", nullptr));
        danmuInput->setPlaceholderText(QCoreApplication::translate("InteractDialog", "\350\276\223\345\205\245\345\274\271\345\271\225\345\206\205\345\256\271...", nullptr));
        sendDanmuBtn->setText(QCoreApplication::translate("InteractDialog", "\345\217\221\351\200\201\345\274\271\345\271\225", nullptr));
        connectBtn->setText(QCoreApplication::translate("InteractDialog", "\350\277\236\346\216\245\346\234\215\345\212\241\345\231\250", nullptr));
        disconnectBtn->setText(QCoreApplication::translate("InteractDialog", "\346\226\255\345\274\200\350\277\236\346\216\245", nullptr));
    } // retranslateUi

};

namespace Ui {
    class InteractDialog: public Ui_InteractDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_INTERACT_DIALOG_H
