-- ============================================
-- 数据库增量更新日志
-- 规则：每次修改表结构时，将ALTER/CREATE语句追加到此处
-- 执行方式：git pull 后运行 run_update_log.bat 或手动执行此脚本
-- ============================================

-- 版本 2026-07-13 重构作业数据模型：拆分父作业与学生提交为独立表
-- 新增 t_homework_submit 学生提交子作业表
CREATE TABLE IF NOT EXISTS t_homework_submit (
  submit_id INT AUTO_INCREMENT PRIMARY KEY,
  homework_id INT NOT NULL,
  stu_id INT NOT NULL,
  content TEXT COMMENT '文字作答内容',
  version INT DEFAULT 1 COMMENT '提交版本号，每次重提交递增',
  is_late TINYINT DEFAULT 0 COMMENT '0正常提交 1迟交',
  score TINYINT COMMENT '百分制分数',
  level VARCHAR(10) COMMENT '等级评级 A/B/C/D',
  teacher_comment VARCHAR(1024) COMMENT '教师评语',
  submit_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  correct_time DATETIME,
  status TINYINT DEFAULT 0 COMMENT '0未提交 1已提交待批改 2已批改完成',
  FOREIGN KEY (homework_id) REFERENCES t_homework(hw_id),
  FOREIGN KEY (stu_id) REFERENCES t_user(user_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 版本 2026-07-14 修改 t_homework 表：添加作业状态字段
ALTER TABLE t_homework ADD COLUMN IF NOT EXISTS status TINYINT DEFAULT 0 COMMENT '0草稿 1已发布';

-- 版本 2026-07-13 修改 t_homework 父作业表：重命名字段并添加撤回标记
ALTER TABLE t_homework ADD COLUMN IF NOT EXISTS correct_type TINYINT DEFAULT 0 COMMENT '0手动批改 1系统归档无需批改';
ALTER TABLE t_homework ADD COLUMN IF NOT EXISTS is_cancel TINYINT DEFAULT 0 COMMENT '0正常 1已撤回作废';
UPDATE t_homework SET correct_type = grade_mode WHERE grade_mode IS NOT NULL AND correct_type = 0;

-- 版本 2026-07-13 修改 t_homework_file 附件表：添加 submit_id 关联学生提交
ALTER TABLE t_homework_file ADD COLUMN IF NOT EXISTS submit_id INT COMMENT '关联学生提交ID';
ALTER TABLE t_homework_file ADD CONSTRAINT IF NOT EXISTS fk_hw_file_submit FOREIGN KEY (submit_id) REFERENCES t_homework_submit(submit_id);
-- 版本 2026-07-13 修改 t_homework 父作业表：重命名字段并添加撤回标记
ALTER TABLE IF EXISTS t_homework ADD COLUMN IF NOT EXISTS correct_type TINYINT DEFAULT 0 COMMENT '0手动批改 1系统归档无需批改';
ALTER TABLE IF EXISTS t_homework ADD COLUMN IF NOT EXISTS is_cancel TINYINT DEFAULT 0 COMMENT '0正常 1已撤回作废';
UPDATE t_homework SET correct_type = grade_mode WHERE grade_mode IS NOT NULL AND correct_type = 0;

-- 版本 2026-07-13 修改 t_homework_file 附件表：添加 submit_id 关联学生提交
ALTER TABLE IF EXISTS t_homework_file ADD COLUMN IF NOT EXISTS submit_id INT COMMENT '关联学生提交ID';
ALTER TABLE IF EXISTS t_homework_file ADD CONSTRAINT IF NOT EXISTS fk_hw_file_submit FOREIGN KEY (submit_id) REFERENCES t_homework_submit(submit_id);

-- 版本 2026-07-13 新增敏感词过滤表 t_sensitive_word
CREATE TABLE IF NOT EXISTS t_sensitive_word (
  word_id INT AUTO_INCREMENT PRIMARY KEY,
  word VARCHAR(128) NOT NULL UNIQUE,
  create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  created_by INT,
  FOREIGN KEY (created_by) REFERENCES t_user(user_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
