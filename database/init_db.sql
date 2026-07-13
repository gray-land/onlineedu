CREATE DATABASE IF NOT EXISTS onlineedu DEFAULT CHARACTER SET utf8mb4;
USE onlineedu;

DROP TABLE IF EXISTS live_stream;
DROP TABLE IF EXISTS record_file;
DROP TABLE IF EXISTS t_danmu;
DROP TABLE IF EXISTS t_homework;
DROP TABLE IF EXISTS t_course;
DROP TABLE IF EXISTS t_user;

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
  stu_id INT,
  file_path VARCHAR(255),
  submit_time DATETIME DEFAULT CURRENT_TIMESTAMP,
  score TINYINT,
  comment VARCHAR(512)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS t_danmu (
  danmu_id INT AUTO_INCREMENT PRIMARY KEY,
  course_id INT NOT NULL,
  user_id INT NOT NULL,
  content VARCHAR(512) NOT NULL,
  send_time DATETIME DEFAULT CURRENT_TIMESTAMP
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
