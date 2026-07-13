/********************************************************************************
** Form generated from reading UI file 'student_homework_detail_dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STUDENT_HOMEWORK_DETAIL_DIALOG_H
#define UI_STUDENT_HOMEWORK_DETAIL_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_StudentHomeworkDetailDialog
{
public:
    QVBoxLayout *verticalLayout;
    QGroupBox *infoGroup;
    QGridLayout *gridLayout;
    QLabel *titleLabel;
    QLabel *hwTitleLabel;
    QLabel *courseLabel;
    QLabel *courseNameLabel;
    QLabel *deadlineLabel;
    QLabel *deadlineValueLabel;
    QLabel *countdownLabel;
    QLabel *countdownValueLabel;
    QLabel *allowLateLabel;
    QLabel *allowLateValueLabel;
    QLabel *gradeModeLabel;
    QLabel *gradeModeValueLabel;
    QLabel *versionLabel;
    QComboBox *versionCombo;
    QGroupBox *contentGroup;
    QVBoxLayout *verticalLayout_2;
    QTextEdit *contentTextEdit;
    QGroupBox *teacherFileGroup;
    QVBoxLayout *verticalLayout_3;
    QListWidget *teacherFileList;
    QPushButton *downloadFileBtn;
    QGroupBox *correctionGroup;
    QVBoxLayout *verticalLayout_7;
    QGridLayout *gridLayout_2;
    QLabel *scoreLabel;
    QLabel *scoreValueLabel;
    QLabel *levelLabel;
    QLabel *levelValueLabel;
    QLabel *commentTitleLabel;
    QTextEdit *commentTextEdit;
    QLabel *correctionFileLabel;
    QListWidget *correctionFileList;
    QPushButton *downloadCorrectionFileBtn;
    QGroupBox *answerGroup;
    QVBoxLayout *verticalLayout_4;
    QLabel *answerLabel;
    QTextEdit *textEdit;
    QLabel *fileLabel;
    QHBoxLayout *horizontalLayout;
    QListWidget *fileList;
    QVBoxLayout *verticalLayout_5;
    QPushButton *addFileBtn;
    QPushButton *removeFileBtn;
    QSpacerItem *verticalSpacer;
    QLabel *statusLabel;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *retrySubmitBtn;
    QPushButton *resubmitBtn;
    QSpacerItem *horizontalSpacer;
    QPushButton *submitBtn;
    QSpacerItem *verticalSpacer_2;

    void setupUi(QDialog *StudentHomeworkDetailDialog)
    {
        if (StudentHomeworkDetailDialog->objectName().isEmpty())
            StudentHomeworkDetailDialog->setObjectName("StudentHomeworkDetailDialog");
        StudentHomeworkDetailDialog->resize(900, 800);
        StudentHomeworkDetailDialog->setAcceptDrops(true);
        verticalLayout = new QVBoxLayout(StudentHomeworkDetailDialog);
        verticalLayout->setObjectName("verticalLayout");
        infoGroup = new QGroupBox(StudentHomeworkDetailDialog);
        infoGroup->setObjectName("infoGroup");
        gridLayout = new QGridLayout(infoGroup);
        gridLayout->setObjectName("gridLayout");
        titleLabel = new QLabel(infoGroup);
        titleLabel->setObjectName("titleLabel");

        gridLayout->addWidget(titleLabel, 0, 0, 1, 1);

        hwTitleLabel = new QLabel(infoGroup);
        hwTitleLabel->setObjectName("hwTitleLabel");
        hwTitleLabel->setStyleSheet(QString::fromUtf8("font-weight: bold; font-size: 14px;"));

        gridLayout->addWidget(hwTitleLabel, 0, 1, 1, 1);

        courseLabel = new QLabel(infoGroup);
        courseLabel->setObjectName("courseLabel");

        gridLayout->addWidget(courseLabel, 0, 2, 1, 1);

        courseNameLabel = new QLabel(infoGroup);
        courseNameLabel->setObjectName("courseNameLabel");

        gridLayout->addWidget(courseNameLabel, 0, 3, 1, 1);

        deadlineLabel = new QLabel(infoGroup);
        deadlineLabel->setObjectName("deadlineLabel");

        gridLayout->addWidget(deadlineLabel, 1, 0, 1, 1);

        deadlineValueLabel = new QLabel(infoGroup);
        deadlineValueLabel->setObjectName("deadlineValueLabel");

        gridLayout->addWidget(deadlineValueLabel, 1, 1, 1, 1);

        countdownLabel = new QLabel(infoGroup);
        countdownLabel->setObjectName("countdownLabel");

        gridLayout->addWidget(countdownLabel, 1, 2, 1, 1);

        countdownValueLabel = new QLabel(infoGroup);
        countdownValueLabel->setObjectName("countdownValueLabel");
        countdownValueLabel->setStyleSheet(QString::fromUtf8("color: green; font-weight: bold;"));

        gridLayout->addWidget(countdownValueLabel, 1, 3, 1, 1);

        allowLateLabel = new QLabel(infoGroup);
        allowLateLabel->setObjectName("allowLateLabel");

        gridLayout->addWidget(allowLateLabel, 2, 0, 1, 1);

        allowLateValueLabel = new QLabel(infoGroup);
        allowLateValueLabel->setObjectName("allowLateValueLabel");

        gridLayout->addWidget(allowLateValueLabel, 2, 1, 1, 1);

        gradeModeLabel = new QLabel(infoGroup);
        gradeModeLabel->setObjectName("gradeModeLabel");

        gridLayout->addWidget(gradeModeLabel, 2, 2, 1, 1);

        gradeModeValueLabel = new QLabel(infoGroup);
        gradeModeValueLabel->setObjectName("gradeModeValueLabel");

        gridLayout->addWidget(gradeModeValueLabel, 2, 3, 1, 1);

        versionLabel = new QLabel(infoGroup);
        versionLabel->setObjectName("versionLabel");

        gridLayout->addWidget(versionLabel, 3, 0, 1, 1);

        versionCombo = new QComboBox(infoGroup);
        versionCombo->setObjectName("versionCombo");

        gridLayout->addWidget(versionCombo, 3, 1, 1, 3);


        verticalLayout->addWidget(infoGroup);

        contentGroup = new QGroupBox(StudentHomeworkDetailDialog);
        contentGroup->setObjectName("contentGroup");
        verticalLayout_2 = new QVBoxLayout(contentGroup);
        verticalLayout_2->setObjectName("verticalLayout_2");
        contentTextEdit = new QTextEdit(contentGroup);
        contentTextEdit->setObjectName("contentTextEdit");
        contentTextEdit->setReadOnly(true);

        verticalLayout_2->addWidget(contentTextEdit);


        verticalLayout->addWidget(contentGroup);

        teacherFileGroup = new QGroupBox(StudentHomeworkDetailDialog);
        teacherFileGroup->setObjectName("teacherFileGroup");
        verticalLayout_3 = new QVBoxLayout(teacherFileGroup);
        verticalLayout_3->setObjectName("verticalLayout_3");
        teacherFileList = new QListWidget(teacherFileGroup);
        teacherFileList->setObjectName("teacherFileList");
        teacherFileList->setSelectionMode(QAbstractItemView::SingleSelection);

        verticalLayout_3->addWidget(teacherFileList);

        downloadFileBtn = new QPushButton(teacherFileGroup);
        downloadFileBtn->setObjectName("downloadFileBtn");

        verticalLayout_3->addWidget(downloadFileBtn);


        verticalLayout->addWidget(teacherFileGroup);

        correctionGroup = new QGroupBox(StudentHomeworkDetailDialog);
        correctionGroup->setObjectName("correctionGroup");
        verticalLayout_7 = new QVBoxLayout(correctionGroup);
        verticalLayout_7->setObjectName("verticalLayout_7");
        gridLayout_2 = new QGridLayout();
        gridLayout_2->setObjectName("gridLayout_2");
        scoreLabel = new QLabel(correctionGroup);
        scoreLabel->setObjectName("scoreLabel");

        gridLayout_2->addWidget(scoreLabel, 0, 0, 1, 1);

        scoreValueLabel = new QLabel(correctionGroup);
        scoreValueLabel->setObjectName("scoreValueLabel");
        scoreValueLabel->setStyleSheet(QString::fromUtf8("font-size: 16px; font-weight: bold;"));

        gridLayout_2->addWidget(scoreValueLabel, 0, 1, 1, 1);

        levelLabel = new QLabel(correctionGroup);
        levelLabel->setObjectName("levelLabel");

        gridLayout_2->addWidget(levelLabel, 0, 2, 1, 1);

        levelValueLabel = new QLabel(correctionGroup);
        levelValueLabel->setObjectName("levelValueLabel");

        gridLayout_2->addWidget(levelValueLabel, 0, 3, 1, 1);


        verticalLayout_7->addLayout(gridLayout_2);

        commentTitleLabel = new QLabel(correctionGroup);
        commentTitleLabel->setObjectName("commentTitleLabel");

        verticalLayout_7->addWidget(commentTitleLabel);

        commentTextEdit = new QTextEdit(correctionGroup);
        commentTextEdit->setObjectName("commentTextEdit");
        commentTextEdit->setReadOnly(true);

        verticalLayout_7->addWidget(commentTextEdit);

        correctionFileLabel = new QLabel(correctionGroup);
        correctionFileLabel->setObjectName("correctionFileLabel");

        verticalLayout_7->addWidget(correctionFileLabel);

        correctionFileList = new QListWidget(correctionGroup);
        correctionFileList->setObjectName("correctionFileList");
        correctionFileList->setSelectionMode(QAbstractItemView::SingleSelection);

        verticalLayout_7->addWidget(correctionFileList);

        downloadCorrectionFileBtn = new QPushButton(correctionGroup);
        downloadCorrectionFileBtn->setObjectName("downloadCorrectionFileBtn");

        verticalLayout_7->addWidget(downloadCorrectionFileBtn);


        verticalLayout->addWidget(correctionGroup);

        answerGroup = new QGroupBox(StudentHomeworkDetailDialog);
        answerGroup->setObjectName("answerGroup");
        verticalLayout_4 = new QVBoxLayout(answerGroup);
        verticalLayout_4->setObjectName("verticalLayout_4");
        answerLabel = new QLabel(answerGroup);
        answerLabel->setObjectName("answerLabel");

        verticalLayout_4->addWidget(answerLabel);

        textEdit = new QTextEdit(answerGroup);
        textEdit->setObjectName("textEdit");

        verticalLayout_4->addWidget(textEdit);

        fileLabel = new QLabel(answerGroup);
        fileLabel->setObjectName("fileLabel");

        verticalLayout_4->addWidget(fileLabel);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        fileList = new QListWidget(answerGroup);
        fileList->setObjectName("fileList");
        fileList->setSelectionMode(QAbstractItemView::SingleSelection);

        horizontalLayout->addWidget(fileList);

        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setObjectName("verticalLayout_5");
        addFileBtn = new QPushButton(answerGroup);
        addFileBtn->setObjectName("addFileBtn");

        verticalLayout_5->addWidget(addFileBtn);

        removeFileBtn = new QPushButton(answerGroup);
        removeFileBtn->setObjectName("removeFileBtn");

        verticalLayout_5->addWidget(removeFileBtn);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_5->addItem(verticalSpacer);


        horizontalLayout->addLayout(verticalLayout_5);


        verticalLayout_4->addLayout(horizontalLayout);

        statusLabel = new QLabel(answerGroup);
        statusLabel->setObjectName("statusLabel");
        statusLabel->setStyleSheet(QString::fromUtf8("color: orange; font-weight: bold;"));

        verticalLayout_4->addWidget(statusLabel);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        retrySubmitBtn = new QPushButton(answerGroup);
        retrySubmitBtn->setObjectName("retrySubmitBtn");
        retrySubmitBtn->setVisible(false);

        horizontalLayout_2->addWidget(retrySubmitBtn);

        resubmitBtn = new QPushButton(answerGroup);
        resubmitBtn->setObjectName("resubmitBtn");
        resubmitBtn->setVisible(false);

        horizontalLayout_2->addWidget(resubmitBtn);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        submitBtn = new QPushButton(answerGroup);
        submitBtn->setObjectName("submitBtn");
        submitBtn->setStyleSheet(QString::fromUtf8("background-color: #4CAF50; color: white; font-weight: bold;"));

        horizontalLayout_2->addWidget(submitBtn);


        verticalLayout_4->addLayout(horizontalLayout_2);


        verticalLayout->addWidget(answerGroup);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer_2);


        retranslateUi(StudentHomeworkDetailDialog);

        QMetaObject::connectSlotsByName(StudentHomeworkDetailDialog);
    } // setupUi

    void retranslateUi(QDialog *StudentHomeworkDetailDialog)
    {
        StudentHomeworkDetailDialog->setWindowTitle(QCoreApplication::translate("StudentHomeworkDetailDialog", "\344\275\234\344\270\232\350\257\246\346\203\205", nullptr));
        infoGroup->setTitle(QCoreApplication::translate("StudentHomeworkDetailDialog", "\344\275\234\344\270\232\344\277\241\346\201\257", nullptr));
        titleLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\344\275\234\344\270\232\346\240\207\351\242\230\357\274\232", nullptr));
        hwTitleLabel->setText(QString());
        courseLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\346\211\200\345\261\236\350\257\276\347\250\213\357\274\232", nullptr));
        courseNameLabel->setText(QString());
        deadlineLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\346\210\252\346\255\242\346\227\266\351\227\264\357\274\232", nullptr));
        deadlineValueLabel->setText(QString());
        countdownLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\345\211\251\344\275\231\346\227\266\351\227\264\357\274\232", nullptr));
        countdownValueLabel->setText(QString());
        allowLateLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\345\205\201\350\256\270\350\277\237\344\272\244\357\274\232", nullptr));
        allowLateValueLabel->setText(QString());
        gradeModeLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\346\211\271\346\224\271\346\250\241\345\274\217\357\274\232", nullptr));
        gradeModeValueLabel->setText(QString());
        versionLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\347\211\210\346\234\254\345\216\206\345\217\262\357\274\232", nullptr));
        contentGroup->setTitle(QCoreApplication::translate("StudentHomeworkDetailDialog", "\344\275\234\344\270\232\350\257\264\346\230\216", nullptr));
        teacherFileGroup->setTitle(QCoreApplication::translate("StudentHomeworkDetailDialog", "\346\225\231\345\270\210\351\231\204\344\273\266", nullptr));
        downloadFileBtn->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\344\270\213\350\275\275\351\200\211\344\270\255\346\226\207\344\273\266", nullptr));
        correctionGroup->setTitle(QCoreApplication::translate("StudentHomeworkDetailDialog", "\346\211\271\346\224\271\347\273\223\346\236\234", nullptr));
        scoreLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\345\210\206\346\225\260\357\274\232", nullptr));
        scoreValueLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "-", nullptr));
        levelLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\347\255\211\347\272\247\357\274\232", nullptr));
        levelValueLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "-", nullptr));
        commentTitleLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\350\257\204\350\257\255\357\274\232", nullptr));
        correctionFileLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\346\211\271\346\263\250\351\231\204\344\273\266\357\274\232", nullptr));
        downloadCorrectionFileBtn->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\344\270\213\350\275\275\346\211\271\346\263\250\346\226\207\344\273\266", nullptr));
        answerGroup->setTitle(QCoreApplication::translate("StudentHomeworkDetailDialog", "\344\275\234\344\270\232\346\217\220\344\272\244", nullptr));
        answerLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\346\226\207\345\255\227\344\275\234\347\255\224\357\274\232", nullptr));
        fileLabel->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\346\217\220\344\272\244\351\231\204\344\273\266\357\274\210\346\224\257\346\214\201\346\213\226\346\213\275\344\270\212\344\274\240\357\274\211\357\274\232", nullptr));
        addFileBtn->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\346\267\273\345\212\240\346\226\207\344\273\266", nullptr));
        removeFileBtn->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\345\210\240\351\231\244\351\200\211\344\270\255", nullptr));
        statusLabel->setText(QString());
        retrySubmitBtn->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\351\207\215\350\257\225\346\217\220\344\272\244", nullptr));
        resubmitBtn->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\351\207\215\346\226\260\346\217\220\344\272\244", nullptr));
        submitBtn->setText(QCoreApplication::translate("StudentHomeworkDetailDialog", "\346\217\220\344\272\244\344\275\234\344\270\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class StudentHomeworkDetailDialog: public Ui_StudentHomeworkDetailDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STUDENT_HOMEWORK_DETAIL_DIALOG_H
