#include "simple_http_server.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QMimeDatabase>
#include <QRegularExpression>

SimpleHttpServer *SimpleHttpServer::s_instance = nullptr;

SimpleHttpServer::SimpleHttpServer(QObject *parent)
    : QObject(parent)
    , m_server(new QTcpServer(this))
    , m_port(8080)
    , m_serveDir(QCoreApplication::applicationDirPath() + "/recordings")
{
    s_instance = this;
    connect(m_server, &QTcpServer::newConnection,
            this, &SimpleHttpServer::onNewConnection);
}

SimpleHttpServer::~SimpleHttpServer() {
    stop();
    if (s_instance == this) {
        s_instance = nullptr;
    }
}

SimpleHttpServer *SimpleHttpServer::instance() {
    return s_instance;
}

bool SimpleHttpServer::start(quint16 port) {
    if (m_server->isListening()) {
        return true;
    }

    m_port = port;
    if (!m_server->listen(QHostAddress::Any, m_port)) {
        qWarning() << "[FileServer] Failed to start on port" << m_port
                    << ":" << m_server->errorString();
        return false;
    }

    QDir dir(m_serveDir);
    if (!dir.exists()) {
        dir.mkpath(m_serveDir);
    }

    qDebug() << "[FileServer] Started on" << baseUrl()
             << "serving:" << m_serveDir;
    emit serverStarted();
    return true;
}

void SimpleHttpServer::stop() {
    if (m_server->isListening()) {
        m_server->close();
        emit serverStopped();
        qDebug() << "[FileServer] Stopped";
    }
}

bool SimpleHttpServer::isRunning() const {
    return m_server->isListening();
}

quint16 SimpleHttpServer::port() const {
    return m_port;
}

QString SimpleHttpServer::baseUrl() const {
    QString ip = detectLocalIp();
    return QString("http://%1:%2/").arg(ip).arg(m_port);
}

QString SimpleHttpServer::serveDirectory() const {
    return m_serveDir;
}

void SimpleHttpServer::setServeDirectory(const QString &path) {
    m_serveDir = path;
    QDir dir(m_serveDir);
    if (!dir.exists()) {
        dir.mkpath(m_serveDir);
    }
}

void SimpleHttpServer::onNewConnection() {
    while (m_server->hasPendingConnections()) {
        QTcpSocket *socket = m_server->nextPendingConnection();
        connect(socket, &QTcpSocket::readyRead, this, [this, socket]() {
            handleClient(socket);
        });
        connect(socket, &QTcpSocket::disconnected, socket, &QTcpSocket::deleteLater);
    }
}

void SimpleHttpServer::handleClient(QTcpSocket *socket) {
    QByteArray requestData = socket->readAll();
    QString request = QString::fromUtf8(requestData);

    QStringList lines = request.split("\r\n");
    if (lines.isEmpty()) {
        socket->disconnectFromHost();
        return;
    }

    QStringList parts = lines[0].split(' ');
    if (parts.size() < 2 || parts[0] != "GET") {
        sendResponse(socket, 400, "Bad Request", "text/plain",
                     QByteArrayLiteral("Only GET requests are supported"));
        socket->disconnectFromHost();
        return;
    }

    QString requestPath = parts[1];
    requestPath = QUrl::fromPercentEncoding(requestPath.toUtf8());
    if (requestPath.startsWith('/')) {
        requestPath = requestPath.mid(1);
    }

    if (requestPath.contains("..")) {
        sendResponse(socket, 403, "Forbidden", "text/plain",
                     QByteArrayLiteral("Directory traversal is not allowed"));
        socket->disconnectFromHost();
        return;
    }

    // Parse Range header for video seeking support
    qint64 rangeStart = -1, rangeEnd = -1;
    QString rangeHeader;
    for (const QString &line : lines) {
        if (line.startsWith("Range:", Qt::CaseInsensitive)) {
            rangeHeader = line.mid(6).trimmed();
            break;
        }
    }

    QString filePath = QDir(m_serveDir).absoluteFilePath(requestPath);
    QFileInfo fileInfo(filePath);

    if (!fileInfo.exists() || !fileInfo.isFile()) {
        qWarning() << "[FileServer] File not found:" << filePath;
        QString body = QString("File not found: %1").arg(requestPath);
        sendResponse(socket, 404, "Not Found", "text/plain", body.toUtf8());
        socket->disconnectFromHost();
        return;
    }

    if (!rangeHeader.isEmpty()) {
        if (parseRangeHeader(rangeHeader, fileInfo.size(), rangeStart, rangeEnd)) {
            serveFile(socket, requestPath, rangeStart, rangeEnd);
        } else {
            qWarning() << "[FileServer] Invalid Range header:" << rangeHeader;
            serveFile(socket, requestPath);
        }
    } else {
        serveFile(socket, requestPath);
    }
}

void SimpleHttpServer::serveFile(QTcpSocket *socket, const QString &requestPath,
                                  qint64 rangeStart, qint64 rangeEnd) {
    QString filePath = QDir(m_serveDir).absoluteFilePath(requestPath);
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        sendResponse(socket, 500, "Internal Server Error", "text/plain",
                     QByteArrayLiteral("Failed to open file"));
        socket->disconnectFromHost();
        return;
    }

    QString contentType = mimeType(requestPath);
    qint64 fileSize = file.size();

    if (rangeStart >= 0) {
        // Partial content (Range request from media player)
        if (rangeEnd < 0 || rangeEnd >= fileSize) {
            rangeEnd = fileSize - 1;
        }
        qint64 rangeLength = rangeEnd - rangeStart + 1;

        file.seek(rangeStart);
        QByteArray chunk = file.read(rangeLength);
        file.close();

        qDebug() << "[FileServer] Partial:" << requestPath
                 << "bytes" << rangeStart << "-" << rangeEnd << "/" << fileSize;

        sendPartialResponse(socket, contentType, fileSize, rangeStart, rangeEnd, chunk);
    } else {
        // Full content
        QByteArray fileData = file.readAll();
        file.close();

        qDebug() << "[FileServer] Full:" << requestPath
                 << "size:" << fileData.size()
                 << "type:" << contentType;

        sendResponse(socket, 200, "OK", contentType, fileData);
    }

    socket->disconnectFromHost();
}

void SimpleHttpServer::sendResponse(QTcpSocket *socket, int statusCode,
                                     const QString &statusText,
                                     const QString &contentType,
                                     const QByteArray &body) {
    QByteArray response;
    response.append(QString("HTTP/1.1 %1 %2\r\n").arg(statusCode).arg(statusText).toUtf8());
    response.append("Server: OnlineEduPlatform FileServer\r\n");
    response.append(QString("Content-Type: %1\r\n").arg(contentType).toUtf8());
    response.append(QString("Content-Length: %1\r\n").arg(body.size()).toUtf8());
    response.append("Connection: close\r\n");
    response.append("Accept-Ranges: bytes\r\n");
    response.append("Cache-Control: no-cache\r\n");
    response.append("Access-Control-Allow-Origin: *\r\n");
    response.append("\r\n");
    response.append(body);

    socket->write(response);
    socket->flush();
}

void SimpleHttpServer::sendPartialResponse(QTcpSocket *socket,
                                            const QString &contentType,
                                            qint64 fileSize,
                                            qint64 rangeStart, qint64 rangeEnd,
                                            const QByteArray &body) {
    QByteArray response;
    response.append("HTTP/1.1 206 Partial Content\r\n");
    response.append("Server: OnlineEduPlatform FileServer\r\n");
    response.append(QString("Content-Type: %1\r\n").arg(contentType).toUtf8());
    response.append(QString("Content-Length: %1\r\n").arg(body.size()).toUtf8());
    response.append(QString("Content-Range: bytes %1-%2/%3\r\n")
                        .arg(rangeStart).arg(rangeEnd).arg(fileSize).toUtf8());
    response.append("Connection: close\r\n");
    response.append("Accept-Ranges: bytes\r\n");
    response.append("Cache-Control: no-cache\r\n");
    response.append("Access-Control-Allow-Origin: *\r\n");
    response.append("\r\n");
    response.append(body);

    socket->write(response);
    socket->flush();
}

bool SimpleHttpServer::parseRangeHeader(const QString &rangeHeader,
                                         qint64 fileSize,
                                         qint64 &rangeStart,
                                         qint64 &rangeEnd) const {
    if (!rangeHeader.startsWith("bytes=", Qt::CaseInsensitive)) {
        return false;
    }

    QString rangeValue = rangeHeader.mid(6).trimmed();
    if (rangeValue.contains(',')) {
        return false;
    }

    QRegularExpression re(R"(^(\d*)-(\d*)$)");
    QRegularExpressionMatch match = re.match(rangeValue);

    if (!match.hasMatch()) {
        return false;
    }

    QString startStr = match.captured(1);
    QString endStr = match.captured(2);

    if (startStr.isEmpty()) {
        qint64 suffixLength = endStr.toLongLong();
        if (suffixLength <= 0) return false;
        rangeStart = qMax(0LL, fileSize - suffixLength);
        rangeEnd = fileSize - 1;
    } else {
        rangeStart = startStr.toLongLong();
        if (endStr.isEmpty()) {
            rangeEnd = fileSize - 1;
        } else {
            rangeEnd = endStr.toLongLong();
        }
    }

    if (rangeStart < 0 || rangeEnd < 0 || rangeStart >= fileSize) {
        return false;
    }
    if (rangeEnd >= fileSize) {
        rangeEnd = fileSize - 1;
    }

    return true;
}

QString SimpleHttpServer::detectLocalIp() const {
    const QList<QHostAddress> addresses = QNetworkInterface::allAddresses();
    for (const QHostAddress &addr : addresses) {
        if (addr.protocol() == QAbstractSocket::IPv4Protocol
            && !addr.isLoopback()
            && !addr.isLinkLocal()) {
            return addr.toString();
        }
    }
    return "127.0.0.1";
}

QString SimpleHttpServer::mimeType(const QString &filePath) const {
    QMimeDatabase mimeDb;
    return mimeDb.mimeTypeForFile(filePath).name();
}
