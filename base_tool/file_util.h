#ifndef FILE_UTIL_H
#define FILE_UTIL_H

#include <QString>

class FileUtil {
public:
    static bool createDirectory(const QString& path);
    static bool copyFile(const QString& srcPath, const QString& dstPath);
    static QString getFileSuffix(const QString& filePath);
    static bool deleteFile(const QString& path);
};

#endif // FILE_UTIL_H
