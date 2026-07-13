/********************************************************************************
** Form generated from reading UI file 'admin_dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADMIN_DIALOG_H
#define UI_ADMIN_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AdminDialog
{
public:
    QVBoxLayout *verticalLayout;
    QTabWidget *tabWidget;
    QWidget *tabUserMgr;
    QVBoxLayout *verticalLayout_1;
    QHBoxLayout *userBtnLayout;
    QPushButton *addUserBtn;
    QPushButton *disableUserBtn;
    QPushButton *resetPwdBtn;
    QPushButton *deleteUserBtn;
    QPushButton *refreshUserBtn;
    QSpacerItem *horizontalSpacer_user;
    QTableWidget *userTable;
    QWidget *tabCourseMgr;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *courseBtnLayout;
    QPushButton *approveCourseBtn;
    QPushButton *rejectCourseBtn;
    QPushButton *deleteCourseBtn;
    QPushButton *refreshCourseBtn;
    QPushButton *viewLiveBtn;
    QPushButton *viewRecordBtn;
    QSpacerItem *horizontalSpacer_course;
    QTableWidget *courseTable;
    QWidget *tabContentMod;
    QVBoxLayout *verticalLayout_3;
    QTabWidget *contentSubTab;
    QWidget *tabDanmu;
    QVBoxLayout *verticalLayout_danmu;
    QHBoxLayout *danmuBtnLayout;
    QPushButton *deleteDanmuBtn;
    QPushButton *refreshDanmuBtn;
    QSpacerItem *horizontalSpacer_danmu;
    QTableWidget *danmuTable;
    QWidget *tabSensitiveWord;
    QVBoxLayout *verticalLayout_sensitive;
    QHBoxLayout *sensitiveBtnLayout;
    QPushButton *addSensitiveBtn;
    QPushButton *deleteSensitiveBtn;
    QPushButton *refreshSensitiveBtn;
    QSpacerItem *horizontalSpacer_sensitive;
    QTableWidget *sensitiveTable;
    QWidget *tabStats;
    QVBoxLayout *verticalLayout_4;
    QHBoxLayout *statsBtnLayout;
    QPushButton *refreshStatsBtn;
    QSpacerItem *horizontalSpacer_stats;
    QGridLayout *statsGrid;
    QGroupBox *userStatsGroup;
    QVBoxLayout *userStatsForm;
    QLabel *totalUsersLabel;
    QLabel *studentCountLabel;
    QLabel *teacherCountLabel;
    QLabel *adminCountLabel;
    QGroupBox *courseStatsGroup;
    QVBoxLayout *courseStatsForm;
    QLabel *totalCoursesLabel;
    QLabel *pendingCoursesLabel;
    QLabel *approvedCoursesLabel;
    QLabel *rejectedCoursesLabel;
    QGroupBox *contentStatsGroup;
    QVBoxLayout *contentStatsForm;
    QLabel *totalHomeworkLabel;
    QLabel *totalSubmitLabel;
    QLabel *totalDanmuLabel;
    QLabel *totalLiveLabel;
    QLabel *totalRecordLabel;
    QWidget *tabSysMaint;
    QVBoxLayout *verticalLayout_5;
    QHBoxLayout *sysBtnLayout;
    QPushButton *refreshDbBtn;
    QSpacerItem *horizontalSpacer_sys;
    QTableWidget *dbTable;

    void setupUi(QDialog *AdminDialog)
    {
        if (AdminDialog->objectName().isEmpty())
            AdminDialog->setObjectName("AdminDialog");
        AdminDialog->resize(960, 680);
        verticalLayout = new QVBoxLayout(AdminDialog);
        verticalLayout->setObjectName("verticalLayout");
        tabWidget = new QTabWidget(AdminDialog);
        tabWidget->setObjectName("tabWidget");
        tabUserMgr = new QWidget();
        tabUserMgr->setObjectName("tabUserMgr");
        verticalLayout_1 = new QVBoxLayout(tabUserMgr);
        verticalLayout_1->setObjectName("verticalLayout_1");
        userBtnLayout = new QHBoxLayout();
        userBtnLayout->setObjectName("userBtnLayout");
        addUserBtn = new QPushButton(tabUserMgr);
        addUserBtn->setObjectName("addUserBtn");

        userBtnLayout->addWidget(addUserBtn);

        disableUserBtn = new QPushButton(tabUserMgr);
        disableUserBtn->setObjectName("disableUserBtn");

        userBtnLayout->addWidget(disableUserBtn);

        resetPwdBtn = new QPushButton(tabUserMgr);
        resetPwdBtn->setObjectName("resetPwdBtn");

        userBtnLayout->addWidget(resetPwdBtn);

        deleteUserBtn = new QPushButton(tabUserMgr);
        deleteUserBtn->setObjectName("deleteUserBtn");

        userBtnLayout->addWidget(deleteUserBtn);

        refreshUserBtn = new QPushButton(tabUserMgr);
        refreshUserBtn->setObjectName("refreshUserBtn");

        userBtnLayout->addWidget(refreshUserBtn);

        horizontalSpacer_user = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        userBtnLayout->addItem(horizontalSpacer_user);


        verticalLayout_1->addLayout(userBtnLayout);

        userTable = new QTableWidget(tabUserMgr);
        if (userTable->columnCount() < 6)
            userTable->setColumnCount(6);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        userTable->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        userTable->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        userTable->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        userTable->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        userTable->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        userTable->setHorizontalHeaderItem(5, __qtablewidgetitem5);
        userTable->setObjectName("userTable");
        userTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        userTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

        verticalLayout_1->addWidget(userTable);

        tabWidget->addTab(tabUserMgr, QString());
        tabCourseMgr = new QWidget();
        tabCourseMgr->setObjectName("tabCourseMgr");
        verticalLayout_2 = new QVBoxLayout(tabCourseMgr);
        verticalLayout_2->setObjectName("verticalLayout_2");
        courseBtnLayout = new QHBoxLayout();
        courseBtnLayout->setObjectName("courseBtnLayout");
        approveCourseBtn = new QPushButton(tabCourseMgr);
        approveCourseBtn->setObjectName("approveCourseBtn");

        courseBtnLayout->addWidget(approveCourseBtn);

        rejectCourseBtn = new QPushButton(tabCourseMgr);
        rejectCourseBtn->setObjectName("rejectCourseBtn");

        courseBtnLayout->addWidget(rejectCourseBtn);

        deleteCourseBtn = new QPushButton(tabCourseMgr);
        deleteCourseBtn->setObjectName("deleteCourseBtn");

        courseBtnLayout->addWidget(deleteCourseBtn);

        refreshCourseBtn = new QPushButton(tabCourseMgr);
        refreshCourseBtn->setObjectName("refreshCourseBtn");

        courseBtnLayout->addWidget(refreshCourseBtn);

        viewLiveBtn = new QPushButton(tabCourseMgr);
        viewLiveBtn->setObjectName("viewLiveBtn");

        courseBtnLayout->addWidget(viewLiveBtn);

        viewRecordBtn = new QPushButton(tabCourseMgr);
        viewRecordBtn->setObjectName("viewRecordBtn");

        courseBtnLayout->addWidget(viewRecordBtn);

        horizontalSpacer_course = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        courseBtnLayout->addItem(horizontalSpacer_course);


        verticalLayout_2->addLayout(courseBtnLayout);

        courseTable = new QTableWidget(tabCourseMgr);
        if (courseTable->columnCount() < 7)
            courseTable->setColumnCount(7);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        courseTable->setHorizontalHeaderItem(0, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        courseTable->setHorizontalHeaderItem(1, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        courseTable->setHorizontalHeaderItem(2, __qtablewidgetitem8);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        courseTable->setHorizontalHeaderItem(3, __qtablewidgetitem9);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        courseTable->setHorizontalHeaderItem(4, __qtablewidgetitem10);
        QTableWidgetItem *__qtablewidgetitem11 = new QTableWidgetItem();
        courseTable->setHorizontalHeaderItem(5, __qtablewidgetitem11);
        QTableWidgetItem *__qtablewidgetitem12 = new QTableWidgetItem();
        courseTable->setHorizontalHeaderItem(6, __qtablewidgetitem12);
        courseTable->setObjectName("courseTable");
        courseTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        courseTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

        verticalLayout_2->addWidget(courseTable);

        tabWidget->addTab(tabCourseMgr, QString());
        tabContentMod = new QWidget();
        tabContentMod->setObjectName("tabContentMod");
        verticalLayout_3 = new QVBoxLayout(tabContentMod);
        verticalLayout_3->setObjectName("verticalLayout_3");
        contentSubTab = new QTabWidget(tabContentMod);
        contentSubTab->setObjectName("contentSubTab");
        tabDanmu = new QWidget();
        tabDanmu->setObjectName("tabDanmu");
        verticalLayout_danmu = new QVBoxLayout(tabDanmu);
        verticalLayout_danmu->setObjectName("verticalLayout_danmu");
        danmuBtnLayout = new QHBoxLayout();
        danmuBtnLayout->setObjectName("danmuBtnLayout");
        deleteDanmuBtn = new QPushButton(tabDanmu);
        deleteDanmuBtn->setObjectName("deleteDanmuBtn");

        danmuBtnLayout->addWidget(deleteDanmuBtn);

        refreshDanmuBtn = new QPushButton(tabDanmu);
        refreshDanmuBtn->setObjectName("refreshDanmuBtn");

        danmuBtnLayout->addWidget(refreshDanmuBtn);

        horizontalSpacer_danmu = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        danmuBtnLayout->addItem(horizontalSpacer_danmu);


        verticalLayout_danmu->addLayout(danmuBtnLayout);

        danmuTable = new QTableWidget(tabDanmu);
        if (danmuTable->columnCount() < 5)
            danmuTable->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem13 = new QTableWidgetItem();
        danmuTable->setHorizontalHeaderItem(0, __qtablewidgetitem13);
        QTableWidgetItem *__qtablewidgetitem14 = new QTableWidgetItem();
        danmuTable->setHorizontalHeaderItem(1, __qtablewidgetitem14);
        QTableWidgetItem *__qtablewidgetitem15 = new QTableWidgetItem();
        danmuTable->setHorizontalHeaderItem(2, __qtablewidgetitem15);
        QTableWidgetItem *__qtablewidgetitem16 = new QTableWidgetItem();
        danmuTable->setHorizontalHeaderItem(3, __qtablewidgetitem16);
        QTableWidgetItem *__qtablewidgetitem17 = new QTableWidgetItem();
        danmuTable->setHorizontalHeaderItem(4, __qtablewidgetitem17);
        danmuTable->setObjectName("danmuTable");
        danmuTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        danmuTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

        verticalLayout_danmu->addWidget(danmuTable);

        contentSubTab->addTab(tabDanmu, QString());
        tabSensitiveWord = new QWidget();
        tabSensitiveWord->setObjectName("tabSensitiveWord");
        verticalLayout_sensitive = new QVBoxLayout(tabSensitiveWord);
        verticalLayout_sensitive->setObjectName("verticalLayout_sensitive");
        sensitiveBtnLayout = new QHBoxLayout();
        sensitiveBtnLayout->setObjectName("sensitiveBtnLayout");
        addSensitiveBtn = new QPushButton(tabSensitiveWord);
        addSensitiveBtn->setObjectName("addSensitiveBtn");

        sensitiveBtnLayout->addWidget(addSensitiveBtn);

        deleteSensitiveBtn = new QPushButton(tabSensitiveWord);
        deleteSensitiveBtn->setObjectName("deleteSensitiveBtn");

        sensitiveBtnLayout->addWidget(deleteSensitiveBtn);

        refreshSensitiveBtn = new QPushButton(tabSensitiveWord);
        refreshSensitiveBtn->setObjectName("refreshSensitiveBtn");

        sensitiveBtnLayout->addWidget(refreshSensitiveBtn);

        horizontalSpacer_sensitive = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        sensitiveBtnLayout->addItem(horizontalSpacer_sensitive);


        verticalLayout_sensitive->addLayout(sensitiveBtnLayout);

        sensitiveTable = new QTableWidget(tabSensitiveWord);
        if (sensitiveTable->columnCount() < 3)
            sensitiveTable->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem18 = new QTableWidgetItem();
        sensitiveTable->setHorizontalHeaderItem(0, __qtablewidgetitem18);
        QTableWidgetItem *__qtablewidgetitem19 = new QTableWidgetItem();
        sensitiveTable->setHorizontalHeaderItem(1, __qtablewidgetitem19);
        QTableWidgetItem *__qtablewidgetitem20 = new QTableWidgetItem();
        sensitiveTable->setHorizontalHeaderItem(2, __qtablewidgetitem20);
        sensitiveTable->setObjectName("sensitiveTable");
        sensitiveTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        sensitiveTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

        verticalLayout_sensitive->addWidget(sensitiveTable);

        contentSubTab->addTab(tabSensitiveWord, QString());

        verticalLayout_3->addWidget(contentSubTab);

        tabWidget->addTab(tabContentMod, QString());
        tabStats = new QWidget();
        tabStats->setObjectName("tabStats");
        verticalLayout_4 = new QVBoxLayout(tabStats);
        verticalLayout_4->setObjectName("verticalLayout_4");
        statsBtnLayout = new QHBoxLayout();
        statsBtnLayout->setObjectName("statsBtnLayout");
        refreshStatsBtn = new QPushButton(tabStats);
        refreshStatsBtn->setObjectName("refreshStatsBtn");

        statsBtnLayout->addWidget(refreshStatsBtn);

        horizontalSpacer_stats = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        statsBtnLayout->addItem(horizontalSpacer_stats);


        verticalLayout_4->addLayout(statsBtnLayout);

        statsGrid = new QGridLayout();
        statsGrid->setObjectName("statsGrid");
        userStatsGroup = new QGroupBox(tabStats);
        userStatsGroup->setObjectName("userStatsGroup");
        userStatsForm = new QVBoxLayout(userStatsGroup);
        userStatsForm->setObjectName("userStatsForm");
        totalUsersLabel = new QLabel(userStatsGroup);
        totalUsersLabel->setObjectName("totalUsersLabel");

        userStatsForm->addWidget(totalUsersLabel);

        studentCountLabel = new QLabel(userStatsGroup);
        studentCountLabel->setObjectName("studentCountLabel");

        userStatsForm->addWidget(studentCountLabel);

        teacherCountLabel = new QLabel(userStatsGroup);
        teacherCountLabel->setObjectName("teacherCountLabel");

        userStatsForm->addWidget(teacherCountLabel);

        adminCountLabel = new QLabel(userStatsGroup);
        adminCountLabel->setObjectName("adminCountLabel");

        userStatsForm->addWidget(adminCountLabel);


        statsGrid->addWidget(userStatsGroup, 0, 0, 1, 1);

        courseStatsGroup = new QGroupBox(tabStats);
        courseStatsGroup->setObjectName("courseStatsGroup");
        courseStatsForm = new QVBoxLayout(courseStatsGroup);
        courseStatsForm->setObjectName("courseStatsForm");
        totalCoursesLabel = new QLabel(courseStatsGroup);
        totalCoursesLabel->setObjectName("totalCoursesLabel");

        courseStatsForm->addWidget(totalCoursesLabel);

        pendingCoursesLabel = new QLabel(courseStatsGroup);
        pendingCoursesLabel->setObjectName("pendingCoursesLabel");

        courseStatsForm->addWidget(pendingCoursesLabel);

        approvedCoursesLabel = new QLabel(courseStatsGroup);
        approvedCoursesLabel->setObjectName("approvedCoursesLabel");

        courseStatsForm->addWidget(approvedCoursesLabel);

        rejectedCoursesLabel = new QLabel(courseStatsGroup);
        rejectedCoursesLabel->setObjectName("rejectedCoursesLabel");

        courseStatsForm->addWidget(rejectedCoursesLabel);


        statsGrid->addWidget(courseStatsGroup, 0, 1, 1, 1);

        contentStatsGroup = new QGroupBox(tabStats);
        contentStatsGroup->setObjectName("contentStatsGroup");
        contentStatsForm = new QVBoxLayout(contentStatsGroup);
        contentStatsForm->setObjectName("contentStatsForm");
        totalHomeworkLabel = new QLabel(contentStatsGroup);
        totalHomeworkLabel->setObjectName("totalHomeworkLabel");

        contentStatsForm->addWidget(totalHomeworkLabel);

        totalSubmitLabel = new QLabel(contentStatsGroup);
        totalSubmitLabel->setObjectName("totalSubmitLabel");

        contentStatsForm->addWidget(totalSubmitLabel);

        totalDanmuLabel = new QLabel(contentStatsGroup);
        totalDanmuLabel->setObjectName("totalDanmuLabel");

        contentStatsForm->addWidget(totalDanmuLabel);

        totalLiveLabel = new QLabel(contentStatsGroup);
        totalLiveLabel->setObjectName("totalLiveLabel");

        contentStatsForm->addWidget(totalLiveLabel);

        totalRecordLabel = new QLabel(contentStatsGroup);
        totalRecordLabel->setObjectName("totalRecordLabel");

        contentStatsForm->addWidget(totalRecordLabel);


        statsGrid->addWidget(contentStatsGroup, 0, 2, 1, 1);


        verticalLayout_4->addLayout(statsGrid);

        tabWidget->addTab(tabStats, QString());
        tabSysMaint = new QWidget();
        tabSysMaint->setObjectName("tabSysMaint");
        verticalLayout_5 = new QVBoxLayout(tabSysMaint);
        verticalLayout_5->setObjectName("verticalLayout_5");
        sysBtnLayout = new QHBoxLayout();
        sysBtnLayout->setObjectName("sysBtnLayout");
        refreshDbBtn = new QPushButton(tabSysMaint);
        refreshDbBtn->setObjectName("refreshDbBtn");

        sysBtnLayout->addWidget(refreshDbBtn);

        horizontalSpacer_sys = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        sysBtnLayout->addItem(horizontalSpacer_sys);


        verticalLayout_5->addLayout(sysBtnLayout);

        dbTable = new QTableWidget(tabSysMaint);
        if (dbTable->columnCount() < 4)
            dbTable->setColumnCount(4);
        QTableWidgetItem *__qtablewidgetitem21 = new QTableWidgetItem();
        dbTable->setHorizontalHeaderItem(0, __qtablewidgetitem21);
        QTableWidgetItem *__qtablewidgetitem22 = new QTableWidgetItem();
        dbTable->setHorizontalHeaderItem(1, __qtablewidgetitem22);
        QTableWidgetItem *__qtablewidgetitem23 = new QTableWidgetItem();
        dbTable->setHorizontalHeaderItem(2, __qtablewidgetitem23);
        QTableWidgetItem *__qtablewidgetitem24 = new QTableWidgetItem();
        dbTable->setHorizontalHeaderItem(3, __qtablewidgetitem24);
        dbTable->setObjectName("dbTable");
        dbTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        dbTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

        verticalLayout_5->addWidget(dbTable);

        tabWidget->addTab(tabSysMaint, QString());

        verticalLayout->addWidget(tabWidget);


        retranslateUi(AdminDialog);

        tabWidget->setCurrentIndex(0);
        contentSubTab->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(AdminDialog);
    } // setupUi

    void retranslateUi(QDialog *AdminDialog)
    {
        AdminDialog->setWindowTitle(QCoreApplication::translate("AdminDialog", "\347\256\241\347\220\206\346\216\247\345\210\266\345\217\260", nullptr));
        addUserBtn->setText(QCoreApplication::translate("AdminDialog", "\346\226\260\345\242\236\347\224\250\346\210\267", nullptr));
        disableUserBtn->setText(QCoreApplication::translate("AdminDialog", "\347\246\201\347\224\250/\345\220\257\347\224\250", nullptr));
        resetPwdBtn->setText(QCoreApplication::translate("AdminDialog", "\351\207\215\347\275\256\345\257\206\347\240\201", nullptr));
        deleteUserBtn->setText(QCoreApplication::translate("AdminDialog", "\345\210\240\351\231\244\347\224\250\346\210\267", nullptr));
        refreshUserBtn->setText(QCoreApplication::translate("AdminDialog", "\345\210\267\346\226\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem = userTable->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("AdminDialog", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = userTable->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("AdminDialog", "\347\224\250\346\210\267\345\220\215", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = userTable->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("AdminDialog", "\345\247\223\345\220\215", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = userTable->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("AdminDialog", "\346\211\213\346\234\272\345\217\267", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = userTable->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("AdminDialog", "\350\247\222\350\211\262", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = userTable->horizontalHeaderItem(5);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("AdminDialog", "\347\212\266\346\200\201", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabUserMgr), QCoreApplication::translate("AdminDialog", "\350\264\246\345\217\267\346\235\203\351\231\220\347\256\241\347\220\206", nullptr));
        approveCourseBtn->setText(QCoreApplication::translate("AdminDialog", "\345\256\241\346\240\270\351\200\232\350\277\207", nullptr));
        rejectCourseBtn->setText(QCoreApplication::translate("AdminDialog", "\351\251\263\345\233\236\350\257\276\347\250\213", nullptr));
        deleteCourseBtn->setText(QCoreApplication::translate("AdminDialog", "\345\210\240\351\231\244\350\257\276\347\250\213", nullptr));
        refreshCourseBtn->setText(QCoreApplication::translate("AdminDialog", "\345\210\267\346\226\260", nullptr));
        viewLiveBtn->setText(QCoreApplication::translate("AdminDialog", "\346\237\245\347\234\213\347\233\264\346\222\255\350\256\260\345\275\225", nullptr));
        viewRecordBtn->setText(QCoreApplication::translate("AdminDialog", "\346\237\245\347\234\213\345\275\225\346\222\255\350\265\204\346\272\220", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = courseTable->horizontalHeaderItem(0);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("AdminDialog", "\350\257\276\347\250\213ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = courseTable->horizontalHeaderItem(1);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("AdminDialog", "\350\257\276\347\250\213\345\220\215\347\247\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = courseTable->horizontalHeaderItem(2);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("AdminDialog", "\346\225\231\345\270\210ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem9 = courseTable->horizontalHeaderItem(3);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("AdminDialog", "\346\217\217\350\277\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem10 = courseTable->horizontalHeaderItem(4);
        ___qtablewidgetitem10->setText(QCoreApplication::translate("AdminDialog", "\344\273\267\346\240\274", nullptr));
        QTableWidgetItem *___qtablewidgetitem11 = courseTable->horizontalHeaderItem(5);
        ___qtablewidgetitem11->setText(QCoreApplication::translate("AdminDialog", "\350\257\276\346\227\266", nullptr));
        QTableWidgetItem *___qtablewidgetitem12 = courseTable->horizontalHeaderItem(6);
        ___qtablewidgetitem12->setText(QCoreApplication::translate("AdminDialog", "\347\212\266\346\200\201", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabCourseMgr), QCoreApplication::translate("AdminDialog", "\350\257\276\347\250\213\345\205\250\345\261\200\347\256\241\347\220\206", nullptr));
        deleteDanmuBtn->setText(QCoreApplication::translate("AdminDialog", "\345\210\240\351\231\244\351\200\211\344\270\255\345\274\271\345\271\225", nullptr));
        refreshDanmuBtn->setText(QCoreApplication::translate("AdminDialog", "\345\210\267\346\226\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem13 = danmuTable->horizontalHeaderItem(0);
        ___qtablewidgetitem13->setText(QCoreApplication::translate("AdminDialog", "\345\274\271\345\271\225ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem14 = danmuTable->horizontalHeaderItem(1);
        ___qtablewidgetitem14->setText(QCoreApplication::translate("AdminDialog", "\350\257\276\347\250\213ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem15 = danmuTable->horizontalHeaderItem(2);
        ___qtablewidgetitem15->setText(QCoreApplication::translate("AdminDialog", "\347\224\250\346\210\267", nullptr));
        QTableWidgetItem *___qtablewidgetitem16 = danmuTable->horizontalHeaderItem(3);
        ___qtablewidgetitem16->setText(QCoreApplication::translate("AdminDialog", "\345\206\205\345\256\271", nullptr));
        QTableWidgetItem *___qtablewidgetitem17 = danmuTable->horizontalHeaderItem(4);
        ___qtablewidgetitem17->setText(QCoreApplication::translate("AdminDialog", "\345\217\221\351\200\201\346\227\266\351\227\264", nullptr));
        contentSubTab->setTabText(contentSubTab->indexOf(tabDanmu), QCoreApplication::translate("AdminDialog", "\345\274\271\345\271\225\347\256\241\347\220\206", nullptr));
        addSensitiveBtn->setText(QCoreApplication::translate("AdminDialog", "\346\226\260\345\242\236\346\225\217\346\204\237\350\257\215", nullptr));
        deleteSensitiveBtn->setText(QCoreApplication::translate("AdminDialog", "\345\210\240\351\231\244\346\225\217\346\204\237\350\257\215", nullptr));
        refreshSensitiveBtn->setText(QCoreApplication::translate("AdminDialog", "\345\210\267\346\226\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem18 = sensitiveTable->horizontalHeaderItem(0);
        ___qtablewidgetitem18->setText(QCoreApplication::translate("AdminDialog", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem19 = sensitiveTable->horizontalHeaderItem(1);
        ___qtablewidgetitem19->setText(QCoreApplication::translate("AdminDialog", "\346\225\217\346\204\237\350\257\215", nullptr));
        QTableWidgetItem *___qtablewidgetitem20 = sensitiveTable->horizontalHeaderItem(2);
        ___qtablewidgetitem20->setText(QCoreApplication::translate("AdminDialog", "\345\210\233\345\273\272\346\227\266\351\227\264", nullptr));
        contentSubTab->setTabText(contentSubTab->indexOf(tabSensitiveWord), QCoreApplication::translate("AdminDialog", "\346\225\217\346\204\237\350\257\215\347\256\241\347\220\206", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabContentMod), QCoreApplication::translate("AdminDialog", "\345\206\205\345\256\271\351\243\216\346\216\247\347\256\241\347\220\206", nullptr));
        refreshStatsBtn->setText(QCoreApplication::translate("AdminDialog", "\345\210\267\346\226\260\347\273\237\350\256\241", nullptr));
        userStatsGroup->setTitle(QCoreApplication::translate("AdminDialog", "\347\224\250\346\210\267\347\273\237\350\256\241", nullptr));
        totalUsersLabel->setText(QCoreApplication::translate("AdminDialog", "\346\200\273\347\224\250\346\210\267\346\225\260: 0", nullptr));
        studentCountLabel->setText(QCoreApplication::translate("AdminDialog", "\345\255\246\347\224\237\344\272\272\346\225\260: 0", nullptr));
        teacherCountLabel->setText(QCoreApplication::translate("AdminDialog", "\346\225\231\345\270\210\344\272\272\346\225\260: 0", nullptr));
        adminCountLabel->setText(QCoreApplication::translate("AdminDialog", "\347\256\241\347\220\206\345\221\230\344\272\272\346\225\260: 0", nullptr));
        courseStatsGroup->setTitle(QCoreApplication::translate("AdminDialog", "\350\257\276\347\250\213\347\273\237\350\256\241", nullptr));
        totalCoursesLabel->setText(QCoreApplication::translate("AdminDialog", "\346\200\273\350\257\276\347\250\213\346\225\260: 0", nullptr));
        pendingCoursesLabel->setText(QCoreApplication::translate("AdminDialog", "\345\276\205\345\256\241\346\240\270: 0", nullptr));
        approvedCoursesLabel->setText(QCoreApplication::translate("AdminDialog", "\345\267\262\344\270\212\346\236\266: 0", nullptr));
        rejectedCoursesLabel->setText(QCoreApplication::translate("AdminDialog", "\345\267\262\351\251\263\345\233\236: 0", nullptr));
        contentStatsGroup->setTitle(QCoreApplication::translate("AdminDialog", "\345\206\205\345\256\271\346\225\260\346\215\256", nullptr));
        totalHomeworkLabel->setText(QCoreApplication::translate("AdminDialog", "\344\275\234\344\270\232\346\200\273\346\225\260: 0", nullptr));
        totalSubmitLabel->setText(QCoreApplication::translate("AdminDialog", "\346\217\220\344\272\244\346\200\273\346\225\260: 0", nullptr));
        totalDanmuLabel->setText(QCoreApplication::translate("AdminDialog", "\345\274\271\345\271\225\346\200\273\346\225\260: 0", nullptr));
        totalLiveLabel->setText(QCoreApplication::translate("AdminDialog", "\347\233\264\346\222\255\345\234\272\346\254\241: 0", nullptr));
        totalRecordLabel->setText(QCoreApplication::translate("AdminDialog", "\345\275\225\346\222\255\350\265\204\346\272\220: 0", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabStats), QCoreApplication::translate("AdminDialog", "\345\205\250\345\271\263\345\217\260\346\225\260\346\215\256\347\273\237\350\256\241", nullptr));
        refreshDbBtn->setText(QCoreApplication::translate("AdminDialog", "\345\210\267\346\226\260\345\255\230\345\202\250\347\212\266\346\200\201", nullptr));
        QTableWidgetItem *___qtablewidgetitem21 = dbTable->horizontalHeaderItem(0);
        ___qtablewidgetitem21->setText(QCoreApplication::translate("AdminDialog", "\346\225\260\346\215\256\350\241\250", nullptr));
        QTableWidgetItem *___qtablewidgetitem22 = dbTable->horizontalHeaderItem(1);
        ___qtablewidgetitem22->setText(QCoreApplication::translate("AdminDialog", "\350\256\260\345\275\225\346\225\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem23 = dbTable->horizontalHeaderItem(2);
        ___qtablewidgetitem23->setText(QCoreApplication::translate("AdminDialog", "\346\225\260\346\215\256\345\244\247\345\260\217", nullptr));
        QTableWidgetItem *___qtablewidgetitem24 = dbTable->horizontalHeaderItem(3);
        ___qtablewidgetitem24->setText(QCoreApplication::translate("AdminDialog", "\347\264\242\345\274\225\345\244\247\345\260\217", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabSysMaint), QCoreApplication::translate("AdminDialog", "\347\263\273\347\273\237\347\273\264\346\212\244", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AdminDialog: public Ui_AdminDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADMIN_DIALOG_H
