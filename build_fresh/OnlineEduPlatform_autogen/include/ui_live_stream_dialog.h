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
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_LiveStreamDialog
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *courseLayout;
    QLabel *courseLabel;
    QComboBox *courseComboBox;
    QLabel *statusLabel;
    QVideoWidget *videoWidget;
    QHBoxLayout *controlLayout;
    QPushButton *toggleLiveBtn;
    QPushButton *toggleRecordBtn;
    QSpacerItem *horizontalSpacer;
    QPushButton *closeBtn;

    void setupUi(QDialog *LiveStreamDialog)
    {
        if (LiveStreamDialog->objectName().isEmpty())
            LiveStreamDialog->setObjectName("LiveStreamDialog");
        LiveStreamDialog->resize(800, 600);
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

        statusLabel = new QLabel(LiveStreamDialog);
        statusLabel->setObjectName("statusLabel");
        statusLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);

        courseLayout->addWidget(statusLabel);


        verticalLayout->addLayout(courseLayout);

        videoWidget = new QVideoWidget(LiveStreamDialog);
        videoWidget->setObjectName("videoWidget");

        verticalLayout->addWidget(videoWidget);

        controlLayout = new QHBoxLayout();
        controlLayout->setObjectName("controlLayout");
        toggleLiveBtn = new QPushButton(LiveStreamDialog);
        toggleLiveBtn->setObjectName("toggleLiveBtn");

        controlLayout->addWidget(toggleLiveBtn);

        toggleRecordBtn = new QPushButton(LiveStreamDialog);
        toggleRecordBtn->setObjectName("toggleRecordBtn");

        controlLayout->addWidget(toggleRecordBtn);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        controlLayout->addItem(horizontalSpacer);

        closeBtn = new QPushButton(LiveStreamDialog);
        closeBtn->setObjectName("closeBtn");

        controlLayout->addWidget(closeBtn);


        verticalLayout->addLayout(controlLayout);


        retranslateUi(LiveStreamDialog);

        QMetaObject::connectSlotsByName(LiveStreamDialog);
    } // setupUi

    void retranslateUi(QDialog *LiveStreamDialog)
    {
        LiveStreamDialog->setWindowTitle(QCoreApplication::translate("LiveStreamDialog", "\347\233\264\346\222\255\350\257\276\345\240\202", nullptr));
        courseLabel->setText(QCoreApplication::translate("LiveStreamDialog", "\345\275\225\345\210\266\350\257\276\347\250\213\357\274\232", nullptr));
        statusLabel->setText(QCoreApplication::translate("LiveStreamDialog", "\345\207\206\345\244\207\345\260\261\347\273\252", nullptr));
        toggleLiveBtn->setText(QCoreApplication::translate("LiveStreamDialog", "\345\274\200\345\247\213\347\233\264\346\222\255", nullptr));
        toggleRecordBtn->setText(QCoreApplication::translate("LiveStreamDialog", "\345\274\200\345\247\213\345\275\225\350\257\276", nullptr));
        closeBtn->setText(QCoreApplication::translate("LiveStreamDialog", "\345\205\263\351\227\255", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LiveStreamDialog: public Ui_LiveStreamDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LIVE_STREAM_DIALOG_H
