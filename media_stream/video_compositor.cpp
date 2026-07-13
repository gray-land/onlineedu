#include "video_compositor.h"
#include <QPainter>

VideoCompositor::VideoCompositor(QObject *parent) : QObject(parent)
{
}

VideoCompositor::~VideoCompositor()
{
}

QImage VideoCompositor::scale(const QImage& source, int width, int height)
{
    if (source.isNull()) {
        emit errorOccurred(5001, "Source image is null");
        return QImage();
    }

    return source.scaled(width, height, Qt::KeepAspectRatio, Qt::SmoothTransformation);
}

QImage VideoCompositor::crop(const QImage& source, const QRect& rect)
{
    if (source.isNull()) {
        emit errorOccurred(5001, "Source image is null");
        return QImage();
    }

    QRect validRect = rect.intersected(QRect(0, 0, source.width(), source.height()));
    if (validRect.isEmpty()) {
        emit errorOccurred(5001, "Crop rectangle is invalid");
        return QImage();
    }

    return source.copy(validRect);
}

QImage VideoCompositor::overlay(const QImage& background, const QImage& overlay,
                                int x, int y, int width, int height)
{
    if (background.isNull() || overlay.isNull()) {
        emit errorOccurred(5001, "Background or overlay image is null");
        return QImage();
    }

    QImage result = background.copy();
    QImage scaledOverlay = overlay.scaled(width, height, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    QPainter painter(&result);
    painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
    painter.drawImage(QPoint(x, y), scaledOverlay);
    painter.end();

    return result;
}

QImage VideoCompositor::pip(const QImage& mainFrame, const QImage& pipFrame,
                            int pipWidth, int pipHeight, int margin, int position)
{
    QMutexLocker locker(&m_mutex);

    if (!m_pipEnabled || mainFrame.isNull()) {
        return mainFrame;
    }

    if (pipFrame.isNull()) {
        return mainFrame;
    }

    QImage result = mainFrame.copy();
    QImage scaledPip = pipFrame.scaled(pipWidth, pipHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    int x, y;
    switch (position) {
    case 0:
        x = margin;
        y = margin;
        break;
    case 1:
        x = result.width() - scaledPip.width() - margin;
        y = margin;
        break;
    case 2:
        x = margin;
        y = result.height() - scaledPip.height() - margin;
        break;
    case 3:
    default:
        x = result.width() - scaledPip.width() - margin;
        y = result.height() - scaledPip.height() - margin;
        break;
    }

    QPainter painter(&result);
    painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
    painter.drawImage(QPoint(x, y), scaledPip);
    painter.end();

    return result;
}

void VideoCompositor::setPipEnabled(bool enabled)
{
    QMutexLocker locker(&m_mutex);
    m_pipEnabled = enabled;
}

bool VideoCompositor::isPipEnabled() const
{
    return m_pipEnabled;
}