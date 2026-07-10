#include "file_util.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>

bool FileUtil::createDirectory(const QString& path) {
    QDir dir(path);
    if (dir.exists()) {
        return true;
    }
    return dir.mkpath(path);
}

bool FileUtil::copyFile(const QString& srcPath, const QString& dstPath) {
    QFile srcFile(srcPath);
    if (!srcFile.exists()) {
        return false;
    }
    return srcFile.copy(dstPath);
}

QString FileUtil::getFileSuffix(const QString& filePath) {
    QFileInfo fileInfo(filePath);
    return fileInfo.suffix();
}

bool FileUtil::deleteFile(const QString& path) {
    return QFile::remove(path);
}
