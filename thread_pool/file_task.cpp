#include "file_task.h"
#include <QFile>
#include <QDir>

FileTask::FileTask(TaskType type) : type_(type) {}

void FileTask::run() {
    switch (type_) {
    case TaskType::ReadFile: {
        QFile file(file_path_);
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray data = file.readAll();
            file.close();
            if (read_cb_) read_cb_(true, data);
        } else {
            if (read_cb_) read_cb_(false, QByteArray{});
        }
        break;
    }
    case TaskType::WriteFile: {
        QFile file(file_path_);
        if (file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            qint64 bytes = file.write(file_data_);
            file.close();
            if (write_cb_) write_cb_(bytes == file_data_.size(), bytes);
        } else {
            if (write_cb_) write_cb_(false, 0);
        }
        break;
    }
    case TaskType::AppendFile: {
        QFile file(file_path_);
        if (file.open(QIODevice::WriteOnly | QIODevice::Append)) {
            qint64 bytes = file.write(file_data_);
            file.close();
            if (write_cb_) write_cb_(bytes == file_data_.size(), bytes);
        } else {
            if (write_cb_) write_cb_(false, 0);
        }
        break;
    }
    case TaskType::CopyFile: {
        bool success = QFile::copy(src_path_, dst_path_);
        if (bool_cb_) bool_cb_(success);
        break;
    }
    case TaskType::DeleteFile: {
        bool success = QFile::remove(file_path_);
        if (bool_cb_) bool_cb_(success);
        break;
    }
    case TaskType::RenameFile: {
        bool success = QFile::rename(file_path_, new_path_);
        if (bool_cb_) bool_cb_(success);
        break;
    }
    case TaskType::CreateDirectory: {
        bool success = QDir().mkpath(dir_path_);
        if (bool_cb_) bool_cb_(success);
        break;
    }
    case TaskType::GetFileSize: {
        QFile file(file_path_);
        if (file.exists()) {
            qint64 size = file.size();
            if (size_cb_) size_cb_(true, size);
        } else {
            if (size_cb_) size_cb_(false, -1);
        }
        break;
    }
    case TaskType::FileExists: {
        bool exists = QFile::exists(file_path_);
        if (bool_cb_) bool_cb_(exists);
        break;
    }
    }
}

TaskPtr FileTask::createReadFileTask(const QString& filePath, const ReadCallback& cb) {
    auto task = std::make_unique<FileTask>(TaskType::ReadFile);
    task->file_path_ = filePath;
    task->read_cb_ = cb;
    return task;
}

TaskPtr FileTask::createWriteFileTask(const QString& filePath, const QByteArray& data,
                                        const WriteCallback& cb) {
    auto task = std::make_unique<FileTask>(TaskType::WriteFile);
    task->file_path_ = filePath;
    task->file_data_ = data;
    task->write_cb_ = cb;
    return task;
}

TaskPtr FileTask::createAppendFileTask(const QString& filePath, const QByteArray& data,
                                         const WriteCallback& cb) {
    auto task = std::make_unique<FileTask>(TaskType::AppendFile);
    task->file_path_ = filePath;
    task->file_data_ = data;
    task->write_cb_ = cb;
    return task;
}

TaskPtr FileTask::createCopyFileTask(const QString& srcPath, const QString& dstPath,
                                       const BoolCallback& cb) {
    auto task = std::make_unique<FileTask>(TaskType::CopyFile);
    task->src_path_ = srcPath;
    task->dst_path_ = dstPath;
    task->bool_cb_ = cb;
    return task;
}

TaskPtr FileTask::createDeleteFileTask(const QString& filePath, const BoolCallback& cb) {
    auto task = std::make_unique<FileTask>(TaskType::DeleteFile);
    task->file_path_ = filePath;
    task->bool_cb_ = cb;
    return task;
}

TaskPtr FileTask::createRenameFileTask(const QString& oldPath, const QString& newPath,
                                         const BoolCallback& cb) {
    auto task = std::make_unique<FileTask>(TaskType::RenameFile);
    task->file_path_ = oldPath;
    task->new_path_ = newPath;
    task->bool_cb_ = cb;
    return task;
}

TaskPtr FileTask::createCreateDirectoryTask(const QString& dirPath, const BoolCallback& cb) {
    auto task = std::make_unique<FileTask>(TaskType::CreateDirectory);
    task->dir_path_ = dirPath;
    task->bool_cb_ = cb;
    return task;
}

TaskPtr FileTask::createGetFileSizeTask(const QString& filePath, const SizeCallback& cb) {
    auto task = std::make_unique<FileTask>(TaskType::GetFileSize);
    task->file_path_ = filePath;
    task->size_cb_ = cb;
    return task;
}

TaskPtr FileTask::createFileExistsTask(const QString& filePath, const BoolCallback& cb) {
    auto task = std::make_unique<FileTask>(TaskType::FileExists);
    task->file_path_ = filePath;
    task->bool_cb_ = cb;
    return task;
}