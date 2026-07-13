/********************************************************************************
** Form generated from reading UI file 'course_create_dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_COURSE_CREATE_DIALOG_H
#define UI_COURSE_CREATE_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_CourseCreateDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QLineEdit *courseNameEdit;
    QLabel *label_2;
    QTextEdit *courseDescEdit;
    QHBoxLayout *horizontalLayout;
    QLabel *label_3;
    QDoubleSpinBox *priceSpin;
    QLabel *label_4;
    QSpinBox *hourSpin;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *cancelBtn;
    QPushButton *submitBtn;

    void setupUi(QDialog *CourseCreateDialog)
    {
        if (CourseCreateDialog->objectName().isEmpty())
            CourseCreateDialog->setObjectName("CourseCreateDialog");
        CourseCreateDialog->resize(400, 350);
        verticalLayout = new QVBoxLayout(CourseCreateDialog);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(CourseCreateDialog);
        label->setObjectName("label");

        verticalLayout->addWidget(label);

        courseNameEdit = new QLineEdit(CourseCreateDialog);
        courseNameEdit->setObjectName("courseNameEdit");

        verticalLayout->addWidget(courseNameEdit);

        label_2 = new QLabel(CourseCreateDialog);
        label_2->setObjectName("label_2");

        verticalLayout->addWidget(label_2);

        courseDescEdit = new QTextEdit(CourseCreateDialog);
        courseDescEdit->setObjectName("courseDescEdit");

        verticalLayout->addWidget(courseDescEdit);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label_3 = new QLabel(CourseCreateDialog);
        label_3->setObjectName("label_3");

        horizontalLayout->addWidget(label_3);

        priceSpin = new QDoubleSpinBox(CourseCreateDialog);
        priceSpin->setObjectName("priceSpin");
        priceSpin->setMinimum(0.000000000000000);
        priceSpin->setMaximum(99999.990000000005239);

        horizontalLayout->addWidget(priceSpin);

        label_4 = new QLabel(CourseCreateDialog);
        label_4->setObjectName("label_4");

        horizontalLayout->addWidget(label_4);

        hourSpin = new QSpinBox(CourseCreateDialog);
        hourSpin->setObjectName("hourSpin");
        hourSpin->setMinimum(0);
        hourSpin->setMaximum(999);

        horizontalLayout->addWidget(hourSpin);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        cancelBtn = new QPushButton(CourseCreateDialog);
        cancelBtn->setObjectName("cancelBtn");

        horizontalLayout_2->addWidget(cancelBtn);

        submitBtn = new QPushButton(CourseCreateDialog);
        submitBtn->setObjectName("submitBtn");

        horizontalLayout_2->addWidget(submitBtn);


        verticalLayout->addLayout(horizontalLayout_2);


        retranslateUi(CourseCreateDialog);

        QMetaObject::connectSlotsByName(CourseCreateDialog);
    } // setupUi

    void retranslateUi(QDialog *CourseCreateDialog)
    {
        CourseCreateDialog->setWindowTitle(QCoreApplication::translate("CourseCreateDialog", "\346\226\260\345\273\272\350\257\276\347\250\213", nullptr));
        label->setText(QCoreApplication::translate("CourseCreateDialog", "\350\257\276\347\250\213\345\220\215\347\247\260", nullptr));
        label_2->setText(QCoreApplication::translate("CourseCreateDialog", "\350\257\276\347\250\213\346\217\217\350\277\260", nullptr));
        label_3->setText(QCoreApplication::translate("CourseCreateDialog", "\344\273\267\346\240\274", nullptr));
        label_4->setText(QCoreApplication::translate("CourseCreateDialog", "\350\257\276\346\227\266", nullptr));
        cancelBtn->setText(QCoreApplication::translate("CourseCreateDialog", "\345\217\226\346\266\210", nullptr));
        submitBtn->setText(QCoreApplication::translate("CourseCreateDialog", "\346\217\220\344\272\244\345\256\241\346\240\270", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CourseCreateDialog: public Ui_CourseCreateDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_COURSE_CREATE_DIALOG_H
