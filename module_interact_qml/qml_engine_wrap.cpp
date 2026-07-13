#include "qml_engine_wrap.h"
#include <QQuickItem>
#include <QVBoxLayout>
#include <QQmlEngine>
#include <QDebug>
#include "tcp_client.h"

QmlEngineWrap::QmlEngineWrap(QWidget *parent) : QWidget(parent), m_tcpClient(nullptr) {
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    m_quickWidget = new QQuickWidget(this);
    m_quickWidget->setResizeMode(QQuickWidget::SizeRootObjectToView);

    m_qmlContext = m_quickWidget->rootContext();
    m_qmlContext->setContextProperty("qmlEngine", this);

    layout->addWidget(m_quickWidget);
    setLayout(layout);
}

QmlEngineWrap::~QmlEngineWrap() {
    if (m_quickWidget) {
        m_quickWidget->deleteLater();
    }
}

void QmlEngineWrap::loadWhiteboard() {
    QString qmlPath = "qrc:/module_interact_qml/qml_whiteboard.qml";
    m_quickWidget->setSource(QUrl(qmlPath));

    QQuickItem* root = m_quickWidget->rootObject();
    if (root) {
        connect(root, SIGNAL(danmuSendRequested(QString)),
                this, SLOT(onDanmuSendRequested(QString)));
        connect(root, SIGNAL(whiteboardDataChanged(QString)),
                this, SLOT(onWhiteboardDataChanged(QString)));
    }
}

void QmlEngineWrap::loadDanmuArea() {
    QString qmlPath = "qrc:/module_interact_qml/qml_danmu_area.qml";
    m_quickWidget->setSource(QUrl(qmlPath));

    QQuickItem* root = m_quickWidget->rootObject();
    if (root) {
        connect(root, SIGNAL(danmuSendRequested(QString)),
                this, SLOT(onDanmuSendRequested(QString)));
    }
}

void QmlEngineWrap::loadWhiteboardWithDanmu() {
    QString qmlPath = "qrc:/module_interact_qml/qml_whiteboard_with_danmu.qml";
    m_quickWidget->setSource(QUrl(qmlPath));

    for (const QQmlError& error : m_quickWidget->errors()) {
        qDebug() << "QmlEngineWrap: QML Error:" << error.toString();
    }

    if (m_quickWidget->status() == QQuickWidget::Ready) {
        QQuickItem* root = m_quickWidget->rootObject();
        if (root) {
            qDebug() << "QmlEngineWrap: QML loaded, rootObject found!";
            connect(root, SIGNAL(danmuSendRequested(QString)),
                    this, SLOT(onDanmuSendRequested(QString)));
            connect(root, SIGNAL(whiteboardDataChanged(QString)),
                    this, SLOT(onWhiteboardDataChanged(QString)));
        } else {
            qDebug() << "QmlEngineWrap: rootObject is null!";
        }
    } else {
        qDebug() << "QmlEngineWrap: QML status not Ready. Status:" << m_quickWidget->status();
        connect(m_quickWidget, &QQuickWidget::statusChanged, this, [this](QQuickWidget::Status status) {
            if (status == QQuickWidget::Ready) {
                QQuickItem* root = m_quickWidget->rootObject();
                if (root) {
                    qDebug() << "QmlEngineWrap: QML loaded later, rootObject found!";
                    connect(root, SIGNAL(danmuSendRequested(QString)),
                            this, SLOT(onDanmuSendRequested(QString)));
                    connect(root, SIGNAL(whiteboardDataChanged(QString)),
                            this, SLOT(onWhiteboardDataChanged(QString)));
                }
            }
        });
    }
}

void QmlEngineWrap::loadDanmuOverlay() {
    QString qmlPath = "qrc:/module_interact_qml/qml_danmu_overlay.qml";
    m_quickWidget->setSource(QUrl(qmlPath));

    for (const QQmlError& error : m_quickWidget->errors()) {
        qDebug() << "QmlEngineWrap: QML Error:" << error.toString();
    }
}

void QmlEngineWrap::sendDanmu(const QString& text) {
    QQuickItem* root = m_quickWidget->rootObject();
    if (!root) {
        qDebug() << "QmlEngineWrap: rootObject is null, waiting for QML...";
        connect(m_quickWidget, &QQuickWidget::statusChanged, this, [this, text](QQuickWidget::Status status) {
            if (status == QQuickWidget::Ready) {
                QQuickItem* r = m_quickWidget->rootObject();
                if (r) {
                    qDebug() << "QmlEngineWrap: delayed sendDanmu:" << text;
                    QMetaObject::invokeMethod(r, "addDanmu", Q_ARG(QVariant, text));
                }
            }
        });
        return;
    }
    qDebug() << "QmlEngineWrap: calling addDanmu with text:" << text;
    bool success = QMetaObject::invokeMethod(root, "addDanmu",
                                             Q_ARG(QVariant, text));
    if (!success) {
        qDebug() << "QmlEngineWrap: invokeMethod failed!";
    } else {
        qDebug() << "QmlEngineWrap: invokeMethod succeeded!";
    }
}

void QmlEngineWrap::syncWhiteboardData(const QString& data) {
    Q_UNUSED(data);
}

void QmlEngineWrap::setTcpClient(TcpClient* client) {
    m_tcpClient = client;
    if (m_tcpClient) {
        qDebug() << "QmlEngineWrap: TcpClient connected!";
        connect(m_tcpClient, &TcpClient::danmakuReceived,
                this, &QmlEngineWrap::onDanmuFromServer);
        connect(m_tcpClient, &TcpClient::connected, []() {
            qDebug() << "QmlEngineWrap: Network connected!";
        });
        connect(m_tcpClient, &TcpClient::disconnected, []() {
            qDebug() << "QmlEngineWrap: Network disconnected!";
        });
        connect(m_tcpClient, &TcpClient::connectionError, [](const QString& error) {
            qDebug() << "QmlEngineWrap: Network error:" << error;
        });
    }
}

void QmlEngineWrap::onDanmuSendRequested(const QString& text) {
    emit danmuReceived(text);
    sendDanmu(text);
    if (m_tcpClient) {
        qDebug() << "QmlEngineWrap: Sending danmu via network:" << text;
        m_tcpClient->sendDanmaku(text);
    } else {
        qDebug() << "QmlEngineWrap: No TcpClient, sending locally";
    }
}

void QmlEngineWrap::onWhiteboardDataChanged(const QString& data) {
    emit whiteboardSyncData(data);
}

void QmlEngineWrap::onDanmuFromServer(const QString& nickname, const QString& content, const QString& color) {
    Q_UNUSED(nickname);
    Q_UNUSED(color);
    qDebug() << "QmlEngineWrap: Received danmu from server:" << content;
    sendDanmu(content);
}