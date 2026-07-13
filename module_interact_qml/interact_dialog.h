#ifndef INTERACT_DIALOG_H
#define INTERACT_DIALOG_H

#include <QDialog>
#include "qml_engine_wrap.h"

class TcpClient;

namespace Ui {
class InteractDialog;
}

class InteractDialog : public QDialog {
    Q_OBJECT

public:
    explicit InteractDialog(QWidget *parent = nullptr);
    ~InteractDialog();

private slots:
    void on_sendDanmuBtn_clicked();
    void on_danmuReceived(const QString& text);
    void on_connectBtn_clicked();
    void on_disconnectBtn_clicked();

private:
    Ui::InteractDialog *ui;
    QmlEngineWrap* m_qmlEngine;
    TcpClient* m_tcpClient;
};

#endif // INTERACT_DIALOG_H