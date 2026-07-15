/********************************************************************************
** Form generated from reading UI file 'live_stream_dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LIVE_STREAM_DIALOG_H
#define UI_LIVE_STREAM_DIALOG_H

#include <QtCore/QVariant>
#include <QtMultimediaWidgets/QVideoWidget>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LiveStreamDialog
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *courseLayout;
    QLabel *courseLabel;
    QComboBox *courseComboBox;
    QPushButton *importDocBtn;
    QSpacerItem *horizontalSpacer_2;
    QLabel *statusLabel;
    QHBoxLayout *centerLayout;
    QWidget *whiteboardContainer;
    QVBoxLayout *whiteboardLayout;
    QWidget *videoContainer;
    QVBoxLayout *videoLayout;
    QVideoWidget *videoWidget;
    QHBoxLayout *controlLayout;
    QPushButton *toggleLiveBtn;
    QPushButton *toggleRecordBtn;
    QPushButton *viewOnlineBtn;
    QPushButton *cameraBtn;
    QPushButton *micBtn;
    QSpacerItem *horizontalSpacer;
    QLineEdit *danmuInput;
    QPushButton *sendDanmuBtn;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *closeBtn;
    QPlainTextEdit *danmuLog;

    void setupUi(QDialog *LiveStreamDialog)
    {
        if (LiveStreamDialog->objectName().isEmpty())
            LiveStreamDialog->setObjectName("LiveStreamDialog");
        LiveStreamDialog->resize(1000, 700);
        verticalLayout = new QVBoxLayout(LiveStreamDialog);
        verticalLayout->setObjectName("verticalLayout");
        courseLayout = new QHBoxLayout();
        courseLayout->setObjectName("courseLayout");
        courseLabel = new QLabel(LiveStreamDialog);
        courseLabel->setObjectName("courseLabel");

        courseLayout->addWidget(courseLabel);

        courseComboBox = new QComboBox(LiveStreamDialog);
        courseComboBox->setObjectName("courseComboBox");

        courseLayout->addWidget(courseComboBox);

        importDocBtn = new QPushButton(LiveStreamDialog);
        importDocBtn->setObjectName("importDocBtn");

        courseLayout->addWidget(importDocBtn);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        courseLayout->addItem(horizontalSpacer_2);

        statusLabel = new QLabel(LiveStreamDialog);
        statusLabel->setObjectName("statusLabel");
        statusLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);

        courseLayout->addWidget(statusLabel);


        verticalLayout->addLayout(courseLayout);

        centerLayout = new QHBoxLayout();
        centerLayout->setObjectName("centerLayout");
        whiteboardContainer = new QWidget(LiveStreamDialog);
        whiteboardContainer->setObjectName("whiteboardContainer");
        whiteboardLayout = new QVBoxLayout(whiteboardContainer);
        whiteboardLayout->setSpacing(0);
        whiteboardLayout->setContentsMargins(0, 0, 0, 0);
        whiteboardLayout->setObjectName("whiteboardLayout");

        centerLayout->addWidget(whiteboardContainer);

        videoContainer = new QWidget(LiveStreamDialog);
        videoContainer->setObjectName("videoContainer");
        videoContainer->setMinimumWidth(320);
        videoContainer->setMaximumWidth(320);
        videoLayout = new QVBoxLayout(videoContainer);
        videoLayout->setSpacing(0);
        videoLayout->setContentsMargins(0, 0, 0, 0);
        videoLayout->setObjectName("videoLayout");
        videoWidget = new QVideoWidget(videoContainer);
        videoWidget->setObjectName("videoWidget");

        videoLayout->addWidget(videoWidget);


        centerLayout->addWidget(videoContainer);


        verticalLayout->addLayout(centerLayout);

        controlLayout = new QHBoxLayout();
        controlLayout->setObjectName("controlLayout");
        toggleLiveBtn = new QPushButton(LiveStreamDialog);
        toggleLiveBtn->setObjectName("toggleLiveBtn");

        controlLayout->addWidget(toggleLiveBtn);

        toggleRecordBtn = new QPushButton(LiveStreamDialog);
        toggleRecordBtn->setObjectName("toggleRecordBtn");

        controlLayout->addWidget(toggleRecordBtn);

        viewOnlineBtn = new QPushButton(LiveStreamDialog);
        viewOnlineBtn->setObjectName("viewOnlineBtn");

        controlLayout->addWidget(viewOnlineBtn);

        cameraBtn = new QPushButton(LiveStreamDialog);
        cameraBtn->setObjectName("cameraBtn");

        controlLayout->addWidget(cameraBtn);

        micBtn = new QPushButton(LiveStreamDialog);
        micBtn->setObjectName("micBtn");

        controlLayout->addWidget(micBtn);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        controlLayout->addItem(horizontalSpacer);

        danmuInput = new QLineEdit(LiveStreamDialog);
        danmuInput->setObjectName("danmuInput");

        controlLayout->addWidget(danmuInput);

        sendDanmuBtn = new QPushButton(LiveStreamDialog);
        sendDanmuBtn->setObjectName("sendDanmuBtn");

        controlLayout->addWidget(sendDanmuBtn);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        controlLayout->addItem(horizontalSpacer_3);

        closeBtn = new QPushButton(LiveStreamDialog);
        closeBtn->setObjectName("closeBtn");

        controlLayout->addWidget(closeBtn);


        verticalLayout->addLayout(controlLayout);

        danmuLog = new QPlainTextEdit(LiveStreamDialog);
        danmuLog->setObjectName("danmuLog");
        danmuLog->setReadOnly(true);
        danmuLog->setMaximumHeight(80);

        verticalLayout->addWidget(danmuLog);


        retranslateUi(LiveStreamDialog);

        QMetaObject::connectSlotsByName(LiveStreamDialog);
    } // setupUi

    void retranslateUi(QDialog *LiveStreamDialog)
    {
        LiveStreamDialog->setWindowTitle(QCoreApplication::translate("LiveStreamDialog", "\347\233\264\346\222\255\350\257\276\345\240\202", nullptr));
        courseLabel->setText(QCoreApplication::translate("LiveStreamDialog", "\345\275\225\345\210\266\350\257\276\347\250\213\357\274\232", nullptr));
        importDocBtn->setText(QCoreApplication::translate("LiveStreamDialog", "\345\257\274\345\205\245\346\226\207\346\241\243", nullptr));
        statusLabel->setText(QCoreApplication::translate("LiveStreamDialog", "\345\207\206\345\244\207\345\260\261\347\273\252", nullptr));
        toggleLiveBtn->setText(QCoreApplication::translate("LiveStreamDialog", "\345\274\200\345\247\213\347\233\264\346\222\255", nullptr));
        toggleRecordBtn->setText(QCoreApplication::translate("LiveStreamDialog", "\345\274\200\345\247\213\345\275\225\350\257\276", nullptr));
        viewOnlineBtn->setText(QCoreApplication::translate("LiveStreamDialog", "\346\237\245\347\234\213\345\234\250\347\272\277\345\255\246\347\224\237", nullptr));
        cameraBtn->setText(QCoreApplication::translate("LiveStreamDialog", "\345\205\263\351\227\255\346\221\204\345\203\217\345\244\264", nullptr));
        micBtn->setText(QCoreApplication::translate("LiveStreamDialog", "\345\205\263\351\227\255\351\272\246\345\205\213\351\243\216", nullptr));
        danmuInput->setPlaceholderText(QCoreApplication::translate("LiveStreamDialog", "\350\276\223\345\205\245\345\274\271\345\271\225\345\206\205\345\256\271\357\274\214\345\233\236\350\275\246\345\217\221\351\200\201...", nullptr));
        sendDanmuBtn->setText(QCoreApplication::translate("LiveStreamDialog", "\345\217\221\351\200\201\345\274\271\345\271\225", nullptr));
        closeBtn->setText(QCoreApplication::translate("LiveStreamDialog", "\345\205\263\351\227\255", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LiveStreamDialog: public Ui_LiveStreamDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LIVE_STREAM_DIALOG_H
