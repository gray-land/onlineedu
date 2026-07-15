#ifndef QML_ENGINE_WRAP_H
#define QML_ENGINE_WRAP_H

#include <QQuickWidget>
#include <QWidget>
#include <QQmlContext>

class TcpClient;

class QmlEngineWrap : public QWidget {
    Q_OBJECT

public:
    explicit QmlEngineWrap(QWidget *parent = nullptr);
    ~QmlEngineWrap();

    void loadWhiteboard();
    void loadDanmuArea();
    void loadWhiteboardWithDanmu();

    void sendDanmu(const QString& text);
    void syncWhiteboardData(const QString& data);

    void setTcpClient(TcpClient* client);
    QQuickWidget* quickWidget() const;

signals:
    void danmuReceived(const QString& text);
    void whiteboardSyncData(const QString& data);

private slots:
    void onDanmuSendRequested(const QString& text);
    void onWhiteboardDataChanged(const QString& data);

    void onDanmuFromServer(const QString& nickname, const QString& content, const QString& color);

private:
    QQuickWidget* m_quickWidget;
    QQmlContext* m_qmlContext;
    TcpClient* m_tcpClient;
};

#endif // QML_ENGINE_WRAP_H