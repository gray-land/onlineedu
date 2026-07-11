#include "qml_engine_wrap.h"
#include <QQuickItem>
#include <QVBoxLayout>
#include <QQmlEngine>
#include <QDebug>

QmlEngineWrap::QmlEngineWrap(QWidget *parent) : QWidget(parent) {
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    m_quickWidget = new QQuickWidget(this);
    m_quickWidget->setResizeMode(QQuickWidget::SizeRootObjectToView);
    m_quickWidget->setAttribute(Qt::WA_AlwaysStackOnTop);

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

void QmlEngineWrap::onDanmuSendRequested(const QString& text) {
    emit danmuReceived(text);
}

void QmlEngineWrap::onWhiteboardDataChanged(const QString& data) {
    emit whiteboardSyncData(data);
}