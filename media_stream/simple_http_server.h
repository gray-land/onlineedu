#ifndef SIMPLE_HTTP_SERVER_H
#define SIMPLE_HTTP_SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QString>
#include <QDir>
#include <QFileInfo>
#include <QFile>
#include <QUrl>
#include <QNetworkInterface>
#include <QDebug>
#include <QByteArray>

class SimpleHttpServer : public QObject {
    Q_OBJECT

public:
    explicit SimpleHttpServer(QObject *parent = nullptr);
    ~SimpleHttpServer();

    bool start(quint16 port = 8080);
    void stop();
    bool isRunning() const;
    quint16 port() const;

    QString baseUrl() const;
    QString serveDirectory() const;
    void setServeDirectory(const QString &path);

    static SimpleHttpServer *instance();

signals:
    void serverStarted();
    void serverStopped();

private slots:
    void onNewConnection();

private:
    void handleClient(QTcpSocket *socket);
    void serveFile(QTcpSocket *socket, const QString &requestPath,
                   qint64 rangeStart = -1, qint64 rangeEnd = -1);
    void sendResponse(QTcpSocket *socket, int statusCode, const QString &statusText,
                      const QString &contentType, const QByteArray &body);
    void sendPartialResponse(QTcpSocket *socket, const QString &contentType,
                              qint64 fileSize, qint64 rangeStart, qint64 rangeEnd,
                              const QByteArray &body);
    bool parseRangeHeader(const QString &rangeHeader, qint64 fileSize,
                          qint64 &rangeStart, qint64 &rangeEnd) const;
    QString detectLocalIp() const;
    QString mimeType(const QString &filePath) const;

    QTcpServer *m_server;
    quint16 m_port;
    QString m_serveDir;

    static SimpleHttpServer *s_instance;
};

#endif // SIMPLE_HTTP_SERVER_H
#ifndef SIMPLE_HTTP_SERVER_H
#define SIMPLE_HTTP_SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QString>
#include <QDir>
#include <QFileInfo>
#include <QFile>
#include <QUrl>
#include <QNetworkInterface>
#include <QDebug>

class SimpleHttpServer : public QObject {
    Q_OBJECT

public:
    explicit SimpleHttpServer(QObject *parent = nullptr);
    ~SimpleHttpServer();

    bool start(quint16 port = 8080);
    void stop();
    bool isRunning() const;
    quint16 port() const;

    QString baseUrl() const;
    QString serveDirectory() const;
    void setServeDirectory(const QString &path);

    static SimpleHttpServer *instance();

signals:
    void serverStarted();
    void serverStopped();

private slots:
    void onNewConnection();

private:
    void handleClient(QTcpSocket *socket);
    void serveFile(QTcpSocket *socket, const QString &requestPath);
    void sendResponse(QTcpSocket *socket, int statusCode, const QString &statusText,
                      const QString &contentType, const QByteArray &body);
    QString detectLocalIp() const;
    QString mimeType(const QString &filePath) const;

    QTcpServer *m_server;
    quint16 m_port;
    QString m_serveDir;

    static SimpleHttpServer *s_instance;
};

#endif // SIMPLE_HTTP_SERVER_H
