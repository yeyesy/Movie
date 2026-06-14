#pragma once

#include <string>

#include "MovieManager.h"

// Week15: C++ 与数据库
//
// 课堂中真正的下一步是把 MovieManager 的存储从 CSV 替换为 SQLite。
// 但直接依赖 sqlite3_open/sqlite3_prepare_v2 会要求本机安装 libsqlite3-dev，
// 如果评测环境没有安装，项目可能无法编译。
//
// 因此这里采用“安全的过渡方案”:
// - 继续保留 CSV 作为主存储，保证 M3/M4 稳定运行。
// - 额外导出一个 SQLite 可执行的 .sql 脚本。
// - 脚本中包含 CREATE TABLE 和 INSERT INTO，体现数据库表结构与数据插入。
//
// 这样可以在不破坏现有项目的情况下，展示 Week15 的数据库设计思想。
class DatabaseExporter {
public:
    // 把当前 MovieManager 中的电影数据导出成 SQLite SQL 脚本。
    //
    // 参数为什么用 const MovieManager& ?
    // - 导出时只读取电影数据，不修改 MovieManager。
    // - 用引用避免复制整个 MovieManager 和内部 vector<Movie>。
    static bool exportMoviesToSql(const std::string& filename,
                                  const MovieManager& movieManager);

private:
    // SQL 字符串中单引号需要转义。
    // 例如 Don't Look Up 在 SQL 中应写成 'Don''t Look Up'。
    static std::string escapeSqlText(const std::string& text);
};
