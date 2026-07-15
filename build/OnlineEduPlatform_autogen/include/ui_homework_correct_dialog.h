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
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_HomeworkCorrectDialog
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *filterLayout;
    QPushButton *allBtn;
    QPushButton *pendingBtn;
    QPushButton *correctedBtn;
    QPushButton *lateBtn;
    QSpacerItem *filterSpacer;
    QSplitter *mainSplitter;
    QTableWidget *homeworkTable;
    QWidget *previewPanel;
    QHBoxLayout *previewLayout;
    QFrame *answerFrame;
    QVBoxLayout *answerFrameLayout;
    QLabel *answerLabel;
    QTextBrowser *answerPreview;
    QFrame *attachmentFrame;
    QVBoxLayout *attachmentFrameLayout;
    QLabel *attachmentLabel;
    QListWidget *attachmentList;
    QPushButton *downloadBtn;
    QHBoxLayout *gradingLayout;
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
        HomeworkCorrectDialog->resize(1100, 750);
        verticalLayout = new QVBoxLayout(HomeworkCorrectDialog);
        verticalLayout->setSpacing(10);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(16, 16, 16, 16);
        filterLayout = new QHBoxLayout();
        filterLayout->setSpacing(8);
        filterLayout->setObjectName("filterLayout");
        allBtn = new QPushButton(HomeworkCorrectDialog);
        allBtn->setObjectName("allBtn");
        allBtn->setCheckable(true);
        allBtn->setChecked(true);

        filterLayout->addWidget(allBtn);

        pendingBtn = new QPushButton(HomeworkCorrectDialog);
        pendingBtn->setObjectName("pendingBtn");
        pendingBtn->setCheckable(true);

        filterLayout->addWidget(pendingBtn);

        correctedBtn = new QPushButton(HomeworkCorrectDialog);
        correctedBtn->setObjectName("correctedBtn");
        correctedBtn->setCheckable(true);

        filterLayout->addWidget(correctedBtn);

        lateBtn = new QPushButton(HomeworkCorrectDialog);
        lateBtn->setObjectName("lateBtn");
        lateBtn->setCheckable(true);

        filterLayout->addWidget(lateBtn);

        filterSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        filterLayout->addItem(filterSpacer);


        verticalLayout->addLayout(filterLayout);

        mainSplitter = new QSplitter(HomeworkCorrectDialog);
        mainSplitter->setObjectName("mainSplitter");
        mainSplitter->setOrientation(Qt::Vertical);
        mainSplitter->setChildrenCollapsible(false);
        homeworkTable = new QTableWidget(mainSplitter);
        homeworkTable->setObjectName("homeworkTable");
        homeworkTable->setColumnCount(9);
        homeworkTable->setRowCount(0);
        mainSplitter->addWidget(homeworkTable);
        homeworkTable->verticalHeader()->setVisible(false);
        previewPanel = new QWidget(mainSplitter);
        previewPanel->setObjectName("previewPanel");
        previewLayout = new QHBoxLayout(previewPanel);
        previewLayout->setSpacing(8);
        previewLayout->setObjectName("previewLayout");
        previewLayout->setContentsMargins(0, 0, 0, 0);
        answerFrame = new QFrame(previewPanel);
        answerFrame->setObjectName("answerFrame");
        answerFrame->setObjectName(QString::fromUtf8("preview_section"));
        answerFrameLayout = new QVBoxLayout(answerFrame);
        answerFrameLayout->setSpacing(6);
        answerFrameLayout->setObjectName("answerFrameLayout");
        answerFrameLayout->setContentsMargins(8, 8, 8, 8);
        answerLabel = new QLabel(answerFrame);
        answerLabel->setObjectName("answerLabel");
        answerLabel->setStyleSheet(QString::fromUtf8("font-size: 13px; font-weight: bold; color: #374151;"));

        answerFrameLayout->addWidget(answerLabel);

        answerPreview = new QTextBrowser(answerFrame);
        answerPreview->setObjectName("answerPreview");
        answerPreview->setReadOnly(true);

        answerFrameLayout->addWidget(answerPreview);


        previewLayout->addWidget(answerFrame);

        attachmentFrame = new QFrame(previewPanel);
        attachmentFrame->setObjectName("attachmentFrame");
        attachmentFrame->setObjectName(QString::fromUtf8("preview_section"));
        attachmentFrameLayout = new QVBoxLayout(attachmentFrame);
        attachmentFrameLayout->setSpacing(6);
        attachmentFrameLayout->setObjectName("attachmentFrameLayout");
        attachmentFrameLayout->setContentsMargins(8, 8, 8, 8);
        attachmentLabel = new QLabel(attachmentFrame);
        attachmentLabel->setObjectName("attachmentLabel");
        attachmentLabel->setStyleSheet(QString::fromUtf8("font-size: 13px; font-weight: bold; color: #374151;"));

        attachmentFrameLayout->addWidget(attachmentLabel);

        attachmentList = new QListWidget(attachmentFrame);
        attachmentList->setObjectName("attachmentList");
        attachmentList->setAlternatingRowColors(true);
        attachmentList->setSelectionMode(QAbstractItemView::SingleSelection);

        attachmentFrameLayout->addWidget(attachmentList);

        downloadBtn = new QPushButton(attachmentFrame);
        downloadBtn->setObjectName("downloadBtn");

        attachmentFrameLayout->addWidget(downloadBtn);


        previewLayout->addWidget(attachmentFrame);

        mainSplitter->addWidget(previewPanel);

        verticalLayout->addWidget(mainSplitter);

        gradingLayout = new QHBoxLayout();
        gradingLayout->setSpacing(8);
        gradingLayout->setObjectName("gradingLayout");
        label = new QLabel(HomeworkCorrectDialog);
        label->setObjectName("label");

        gradingLayout->addWidget(label);

        scoreSpin = new QSpinBox(HomeworkCorrectDialog);
        scoreSpin->setObjectName("scoreSpin");
        scoreSpin->setMinimum(0);
        scoreSpin->setMaximum(100);

        gradingLayout->addWidget(scoreSpin);

        label_2 = new QLabel(HomeworkCorrectDialog);
        label_2->setObjectName("label_2");

        gradingLayout->addWidget(label_2);

        gradeLevelCombo = new QComboBox(HomeworkCorrectDialog);
        gradeLevelCombo->setObjectName("gradeLevelCombo");

        gradingLayout->addWidget(gradeLevelCombo);

        label_3 = new QLabel(HomeworkCorrectDialog);
        label_3->setObjectName("label_3");

        gradingLayout->addWidget(label_3);

        commentEdit = new QTextEdit(HomeworkCorrectDialog);
        commentEdit->setObjectName("commentEdit");
        commentEdit->setMinimumWidth(200);
        commentEdit->setMaximumHeight(60);

        gradingLayout->addWidget(commentEdit);

        uploadCorrectionBtn = new QPushButton(HomeworkCorrectDialog);
        uploadCorrectionBtn->setObjectName("uploadCorrectionBtn");

        gradingLayout->addWidget(uploadCorrectionBtn);

        submitBtn = new QPushButton(HomeworkCorrectDialog);
        submitBtn->setObjectName("submitBtn");

        gradingLayout->addWidget(submitBtn);

        batchCorrectBtn = new QPushButton(HomeworkCorrectDialog);
        batchCorrectBtn->setObjectName("batchCorrectBtn");

        gradingLayout->addWidget(batchCorrectBtn);

        closeBtn = new QPushButton(HomeworkCorrectDialog);
        closeBtn->setObjectName("closeBtn");

        gradingLayout->addWidget(closeBtn);


        verticalLayout->addLayout(gradingLayout);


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
        answerLabel->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\345\255\246\347\224\237\346\226\207\345\255\227\344\275\234\347\255\224", nullptr));
        answerPreview->setPlaceholderText(QCoreApplication::translate("HomeworkCorrectDialog", "\351\200\211\344\270\255\344\270\212\346\226\271\350\241\250\346\240\274\344\270\255\347\232\204\345\255\246\347\224\237\346\217\220\344\272\244\345\220\216\357\274\214\346\226\207\345\255\227\344\275\234\347\255\224\345\206\205\345\256\271\345\260\206\346\230\276\347\244\272\345\234\250\346\255\244\345\244\204...", nullptr));
        attachmentLabel->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\344\270\212\344\274\240\351\231\204\344\273\266", nullptr));
        downloadBtn->setText(QCoreApplication::translate("HomeworkCorrectDialog", "\344\270\213\350\275\275\351\200\211\344\270\255\351\231\204\344\273\266", nullptr));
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
