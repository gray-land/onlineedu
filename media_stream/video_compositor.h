#ifndef VIDEO_COMPOSITOR_H
#define VIDEO_COMPOSITOR_H

#include <QObject>
#include <QImage>
#include <QMutex>

class VideoCompositor : public QObject
{
    Q_OBJECT
public:
    explicit VideoCompositor(QObject *parent = nullptr);
    ~VideoCompositor();

    QImage scale(const QImage& source, int width, int height);
    QImage crop(const QImage& source, const QRect& rect);

    QImage overlay(const QImage& background, const QImage& overlay,
                   int x, int y, int width, int height);

    QImage pip(const QImage& mainFrame, const QImage& pipFrame,
               int pipWidth = 320, int pipHeight = 240,
               int margin = 20, int position = 0);

    void setPipEnabled(bool enabled);
    bool isPipEnabled() const;

signals:
    void errorOccurred(int errorCode, const QString& message);

private:
    bool m_pipEnabled = false;
    QMutex m_mutex;
};

#endif