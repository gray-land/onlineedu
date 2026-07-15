#ifndef DB_CONFIG_H
#define DB_CONFIG_H

#define DB_HOST "192.168.18.179"
#define DB_PORT 3306
#define DB_USER "user"
// 每个人只修改这一行，填写自己的MySQL密码即可
#define DB_PWD "1"
#define DB_NAME "onlineedu"

// 录播文件存储目录（所有机器的程序都要指向同一个共享路径）
// 建议在MySQL服务器(192.168.18.179)上创建一个共享文件夹，如 D:\recordings
// 然后在各台电脑上映射或直接使用UNC路径
#define RECORD_DIR R"(\\192.168.18.179\recordings)"

#endif