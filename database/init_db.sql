CREATE DATABASE IF NOT EXISTS onlineedu DEFAULT CHARACTER SET utf8mb4;
USE onlineedu;

DROP TABLE IF EXISTS live_stream;
DROP TABLE IF EXISTS record_file;
DROP TABLE IF EXISTS t_danmu;
DROP TABLE IF EXISTS t_homework_submit;
DROP TABLE IF EXISTS t_homework_file;
DROP TABLE IF EXISTS t_homework;
DROP TABLE IF EXISTS t_course;
DROP TABLE IF EXISTS t_user;
DROP TABLE IF EXISTS t_operation_log;

CREATE TABLE IF NOT EXISTS t_user (
  user_id INT AUTO_INCREMENT PRIMARY KEY,
  username VARCHAR(32) NOT NULL UNIQUE,
  password VARCHAR(64) NOT NULL,
  real_name VARCHAR(20),
  phone VARCHAR(11) UNIQUE,
  role TINYINT NOT NULL DEFAULT 0 COMMENT '0学生 1管理员 2教师',
  create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  status TINYINT DEFAULT 1
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS t_course (
  course_id INT AUTO_INCREMENT PRIMARY KEY,
  course_name VARCHAR(64) NOT NULL,
  teacher_id INT NOT NULL,
  course_desc TEXT,
  cover_img VARCHAR(255),
  video_path VARCHAR(255),
  price DECIMAL(10,2) DEFAULT 0,
  total_hour INT DEFAULT 0,
  create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  status TINYINT DEFAULT 0 COMMENT '0待审核 1已上架 2已驳回'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS t_homework (
  hw_id INT AUTO_INCREMENT PRIMARY KEY,
  course_id INT NOT NULL,
  tea_id INT NOT NULL,
  hw_title VARCHAR(64) NOT NULL,
  hw_content TEXT,
  deadline DATETIME,
  allow_late TINYINT DEFAULT 0 COMMENT '0不允许迟交 1允许迟交',
  correct_type TINYINT DEFAULT 0 COMMENT '0手动批改 1系统归档无需批改',
  is_cancel TINYINT DEFAULT 0 COMMENT '0正常 1已撤回作废',
  status TINYINT DEFAULT 0 COMMENT '0草稿 1已发布',
  create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  update_time DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  FOREIGN KEY (course_id) REFERENCES t_course(course_id),
  FOREIGN KEY (tea_id) REFERENCES t_user(user_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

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

CREATE TABLE IF NOT EXISTS t_homework_file (
  file_id INT AUTO_INCREMENT PRIMARY KEY,
  hw_id INT COMMENT '关联父作业ID',
  submit_id INT COMMENT '关联学生提交ID',
  file_name VARCHAR(255) NOT NULL,
  file_path VARCHAR(512) NOT NULL,
  file_size BIGINT DEFAULT 0,
  file_type VARCHAR(32) COMMENT '文件类型',
  upload_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  uploader_id INT COMMENT '上传者ID',
  uploader_type TINYINT DEFAULT 0 COMMENT '0学生 1教师',
  is_correction TINYINT DEFAULT 0 COMMENT '0作业附件 1批改附件',
  FOREIGN KEY (hw_id) REFERENCES t_homework(hw_id),
  FOREIGN KEY (submit_id) REFERENCES t_homework_submit(submit_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS t_operation_log (
  log_id INT AUTO_INCREMENT PRIMARY KEY,
  user_id INT NOT NULL,
  user_name VARCHAR(32),
  user_role TINYINT NOT NULL,
  operation_type VARCHAR(32) NOT NULL COMMENT '操作类型：新增/编辑/撤回/提交/批改/导出',
  operation_target VARCHAR(64) COMMENT '操作目标',
  target_id INT COMMENT '目标ID',
  operation_detail TEXT COMMENT '操作内容',
  operation_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  ip_address VARCHAR(45) COMMENT 'IP地址',
  FOREIGN KEY (user_id) REFERENCES t_user(user_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS t_student_course (
  sc_id INT AUTO_INCREMENT PRIMARY KEY,
  stu_id INT NOT NULL,
  course_id INT NOT NULL,
  enroll_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  FOREIGN KEY (stu_id) REFERENCES t_user(user_id),
  FOREIGN KEY (course_id) REFERENCES t_course(course_id),
  UNIQUE KEY uk_stu_course (stu_id, course_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS t_danmu (
  danmu_id INT AUTO_INCREMENT PRIMARY KEY,
  course_id INT NOT NULL,
  user_id INT NOT NULL,
  content VARCHAR(512) NOT NULL,
  send_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  FOREIGN KEY (course_id) REFERENCES t_course(course_id),
  FOREIGN KEY (user_id) REFERENCES t_user(user_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS record_file (
  record_id INT AUTO_INCREMENT PRIMARY KEY,
  course_id INT NOT NULL,
  file_path VARCHAR(500) NOT NULL,
  file_size BIGINT NOT NULL,
  duration BIGINT NOT NULL,
  create_time DATETIME NOT NULL,
  FOREIGN KEY (course_id) REFERENCES t_course(course_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS live_stream (
  live_id INT AUTO_INCREMENT PRIMARY KEY,
  course_id INT NOT NULL,
  teacher_id INT NOT NULL,
  stream_url VARCHAR(500) NOT NULL,
  start_time DATETIME NOT NULL,
  end_time DATETIME,
  viewer_count INT DEFAULT 0,
  status INT DEFAULT 1,
  duration BIGINT DEFAULT 0,
  FOREIGN KEY (course_id) REFERENCES t_course(course_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

INSERT IGNORE INTO t_user(username, password, real_name, role) VALUES
('admin', 'e10adc3949ba59abbe56e057f20f883e', '超级管理员', 1),
('teacher', 'e10adc3949ba59abbe56e057f20f883e', '授课教师', 2),
('student', 'e10adc3949ba59abbe56e057f20f883e', '学生账号', 0);