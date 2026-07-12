-- ============================================
-- 数据库增量更新日志
-- 规则：每次修改表结构时，将ALTER/CREATE语句追加到此处
-- 执行方式：git pull 后运行 run_update_log.bat 或手动执行此脚本
-- ============================================

-- 版本 2026-07-11 初始创建
-- 无增量更新，预留占位

-- 版本 2026-07-11 增加课程录播视频路径字段
ALTER TABLE t_course ADD COLUMN IF NOT EXISTS video_path VARCHAR(255) NULL COMMENT '录播视频文件路径';

-- 版本 2026-07-12 扩展作业表结构，支持迟交、批改模式、状态管理
ALTER TABLE t_homework ADD COLUMN IF NOT EXISTS allow_late TINYINT DEFAULT 0 COMMENT '0不允许迟交 1允许迟交';
ALTER TABLE t_homework ADD COLUMN IF NOT EXISTS grade_mode TINYINT DEFAULT 0 COMMENT '0手动批改 1系统归档无需批改';
ALTER TABLE t_homework ADD COLUMN IF NOT EXISTS status TINYINT DEFAULT 0 COMMENT '0待发布 1已发布 2已撤回 3已归档';
ALTER TABLE t_homework ADD COLUMN IF NOT EXISTS is_late TINYINT DEFAULT 0 COMMENT '0正常提交 1迟交';
ALTER TABLE t_homework ADD COLUMN IF NOT EXISTS score_level VARCHAR(10) COMMENT '等级评级 A/B/C/D';
ALTER TABLE t_homework ADD COLUMN IF NOT EXISTS correct_time DATETIME;
ALTER TABLE t_homework ADD COLUMN IF NOT EXISTS create_time DATETIME DEFAULT CURRENT_TIMESTAMP;
ALTER TABLE t_homework ADD COLUMN IF NOT EXISTS update_time DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP;

-- 版本 2026-07-12 创建作业附件表
CREATE TABLE IF NOT EXISTS t_homework_file (
  file_id INT AUTO_INCREMENT PRIMARY KEY,
  hw_id INT NOT NULL,
  file_name VARCHAR(255) NOT NULL,
  file_path VARCHAR(512) NOT NULL,
  file_size BIGINT DEFAULT 0,
  file_type VARCHAR(32) COMMENT '文件类型',
  upload_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  uploader_id INT COMMENT '上传者ID',
  uploader_type TINYINT DEFAULT 0 COMMENT '0学生 1教师',
  is_correction TINYINT DEFAULT 0 COMMENT '0作业附件 1批改附件'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 版本 2026-07-12 创建操作日志表
CREATE TABLE IF NOT EXISTS t_operation_log (
  log_id INT AUTO_INCREMENT PRIMARY KEY,
  user_id INT NOT NULL,
  user_name VARCHAR(32),
  user_role TINYINT NOT NULL,
  operation_type VARCHAR(32) NOT NULL COMMENT '操作类型',
  operation_target VARCHAR(64) COMMENT '操作目标',
  target_id INT COMMENT '目标ID',
  operation_detail TEXT COMMENT '操作详情',
  operation_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  ip_address VARCHAR(45) COMMENT 'IP地址'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
