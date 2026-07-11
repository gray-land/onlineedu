#ifndef QML_ENGINE_WRAP_H
#define QML_ENGINE_WRAP_H

#include <QQuickWidget>
#include <QWidget>
#include <QQmlContext>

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

signals:
    void danmuReceived(const QString& text);
    void whiteboardSyncData(const QString& data);

private slots:
    void onDanmuSendRequested(const QString& text);
    void onWhiteboardDataChanged(const QString& data);

private:
    QQuickWidget* m_quickWidget;
    QQmlContext* m_qmlContext;
};

#endif // QML_ENGINE_WRAP_H