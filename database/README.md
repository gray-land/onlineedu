# 数据库同步规范

## 一、方案概述

团队采用**增量更新**方式同步数据库结构，每人拥有独立的本地数据库，通过 `update_log.sql` 记录所有表结构变更。

## 二、文件说明

| 文件 | 用途 | 是否提交Git |
|------|------|-------------|
| `init_db.sql` | 首次初始化脚本，重建整个数据库 | 是 |
| `update_log.sql` | 增量更新脚本，记录所有ALTER/CREATE语句 | 是 |
| `db_config.bat` | 个人数据库配置（用户名、密码） | **否** |
| `run_init_db.bat` | 一键执行初始化脚本 | 是 |
| `run_update_log.bat` | 一键执行增量更新脚本 | 是 |

## 三、工作流程

### 3.1 组长操作（修改表结构时）

1. 在Qt代码中编写建表或ALTER语句
2. 将对应的SQL语句**复制**到 `update_log.sql` 末尾
3. 提交并推送代码：
   ```bash
   git add database/update_log.sql
   git commit -m "feat(db): xxx表新增xxx字段"
   git push
   ```

### 3.2 组员操作（同步更新时）

1. 拉取最新代码：
   ```bash
   git pull
   ```
2. 双击运行 `run_update_log.bat` 或手动执行：
   ```bash
   mysql -u root -p onlineedu < database/update_log.sql
   ```

### 3.3 新人加入/重置数据库

1. 配置 `database/db_config.bat`（可选）
2. 双击运行 `run_init_db.bat`
3. **注意：此操作会删除所有数据！**

## 四、SQL编写规范

### 4.1 必须使用 IF NOT EXISTS / IF EXISTS

```sql
-- 建表时
CREATE TABLE IF NOT EXISTS t_new_table (...);

-- 添加字段时
ALTER TABLE t_user ADD COLUMN IF NOT EXISTS avatar VARCHAR(255);

-- 创建索引时
CREATE INDEX IF NOT EXISTS idx_user_username ON t_user(username);

-- 删除字段时（谨慎使用）
ALTER TABLE t_user DROP COLUMN IF EXISTS old_column;
```

### 4.2 版本注释

每次提交前添加版本注释：

```sql
-- ============================================
-- 版本 2026-07-11 14:30
-- 作者: 张三
-- 内容: t_user表新增avatar字段（头像路径）
-- ============================================
ALTER TABLE t_user ADD COLUMN IF NOT EXISTS avatar VARCHAR(255);
```

### 4.3 禁止使用 DROP TABLE

在 `update_log.sql` 中**禁止**使用 `DROP TABLE`，如需删除表结构，请谨慎评估并单独沟通。

## 五、配置说明

### 5.1 db_config.bat 示例

```bat
@echo off
set DB_HOST=localhost
set DB_PORT=3306
set DB_USER=root
set DB_PASSWORD=你的密码
set DB_NAME=onlineedu
```

此文件已加入 `.gitignore`，不会被提交。

### 5.2 环境要求

- MySQL 5.7+ 或 MySQL 8.0+
- `mysql` 命令行工具需在系统 PATH 中

## 六、常见问题

### Q1: 执行脚本提示 "mysql 不是内部或外部命令"

A: 将 MySQL 的 `bin` 目录添加到系统 PATH，或在脚本中指定完整路径。

### Q2: 更新失败，如何排查？

A: 手动执行以下命令查看详细错误：
```bash
mysql -u root -p onlineedu
source database/update_log.sql;
```

### Q3: 可以在 update_log.sql 中写 INSERT 语句吗？

A: 可以，但仅限**基础数据**（如字典数据），**禁止**插入测试数据或业务数据。

## 七、示例

假设组长需要给 `t_user` 表新增 `email` 字段：

1. 在 Qt 代码中执行的 SQL：
   ```sql
   ALTER TABLE t_user ADD COLUMN email VARCHAR(128) UNIQUE;
   ```

2. 在 `update_log.sql` 末尾追加：
   ```sql
   -- ============================================
   -- 版本 2026-07-12 10:00
   -- 作者: 张三
   -- 内容: t_user表新增email字段
   -- ============================================
   ALTER TABLE t_user ADD COLUMN IF NOT EXISTS email VARCHAR(128) UNIQUE;
   ```

3. 提交推送后，组员执行 `run_update_log.bat` 即可自动同步。