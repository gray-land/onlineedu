#pragma once

#include "task_base.h"

#include <QString>
#include <QByteArray>
#include <functional>

class FileTask : public TaskBase {
public:
    using ReadCallback = std::function<void(bool success, const QByteArray& data)>;
    using WriteCallback = std::function<void(bool success, qint64 bytesWritten)>;
    using BoolCallback = std::function<void(bool success)>;
    using SizeCallback = std::function<void(bool success, qint64 fileSize)>;

    enum class TaskType {
        ReadFile,
        WriteFile,
        AppendFile,
        CopyFile,
        DeleteFile,
        RenameFile,
        CreateDirectory,
        GetFileSize,
        FileExists
    };

    FileTask(TaskType type);

    void run() override;

    static TaskPtr createReadFileTask(const QString& filePath, const ReadCallback& cb);
    static TaskPtr createWriteFileTask(const QString& filePath, const QByteArray& data,
                                        const WriteCallback& cb);
    static TaskPtr createAppendFileTask(const QString& filePath, const QByteArray& data,
                                         const WriteCallback& cb);
    static TaskPtr createCopyFileTask(const QString& srcPath, const QString& dstPath,
                                       const BoolCallback& cb);
    static TaskPtr createDeleteFileTask(const QString& filePath, const BoolCallback& cb);
    static TaskPtr createRenameFileTask(const QString& oldPath, const QString& newPath,
                                         const BoolCallback& cb);
    static TaskPtr createCreateDirectoryTask(const QString& dirPath, const BoolCallback& cb);
    static TaskPtr createGetFileSizeTask(const QString& filePath, const SizeCallback& cb);
    static TaskPtr createFileExistsTask(const QString& filePath, const BoolCallback& cb);

private:
    TaskType type_;

    QString file_path_;
    QString src_path_;
    QString dst_path_;
    QString new_path_;
    QString dir_path_;
    QByteArray file_data_;

    ReadCallback read_cb_;
    WriteCallback write_cb_;
    BoolCallback bool_cb_;
    SizeCallback size_cb_;
};