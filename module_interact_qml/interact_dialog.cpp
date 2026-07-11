#include "interact_dialog.h"
#include "ui_interact_dialog.h"
#include <QMessageBox>

InteractDialog::InteractDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::InteractDialog),
    m_qmlEngine(nullptr) {
    ui->setupUi(this);

    m_qmlEngine = new QmlEngineWrap(this);
    ui->qmlContainer->layout()->addWidget(m_qmlEngine);

    connect(m_qmlEngine, &QmlEngineWrap::danmuReceived,
            this, &InteractDialog::on_danmuReceived);

    m_qmlEngine->loadWhiteboardWithDanmu();
}

InteractDialog::~InteractDialog() {
    delete m_qmlEngine;
    delete ui;
}

void InteractDialog::on_sendDanmuBtn_clicked() {
    QString text = ui->danmuInput->text().trimmed();
    if (text.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入弹幕内容");
        return;
    }
    m_qmlEngine->sendDanmu(text);
    ui->danmuInput->clear();
}

void InteractDialog::on_danmuReceived(const QString& text) {
    ui->danmuLog->appendPlainText(text);
}