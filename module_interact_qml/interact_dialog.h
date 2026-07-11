#ifndef INTERACT_DIALOG_H
#define INTERACT_DIALOG_H

#include <QDialog>
#include "qml_engine_wrap.h"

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

private:
    Ui::InteractDialog *ui;
    QmlEngineWrap* m_qmlEngine;
};

#endif // INTERACT_DIALOG_H