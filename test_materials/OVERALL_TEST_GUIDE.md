# Overall Test Guide

这份资料用于测试当前 `movie_recommender` 的整体功能。

测试目标：
- 确认程序可以正常编译和启动
- 确认 CSV 文件能正常加载与保存
- 确认电影 / 用户 / 评分 / 相似度 / 推荐功能都能工作
- 确认主要边界情况不会让程序崩溃

## 1. 编译与启动

在项目目录运行：

```bash
cd /Users/yeye/c++/m3_7
make
./main
```

预期结果：
- `make` 成功
- 程序显示主菜单
- 启动时输出 `Data loaded successfully.`

## 2. 当前默认数据能测什么

当前 `data/` 目录默认可以直接测试这些功能：
- 显示全部电影
- 显示全部用户
- 显示全部评分
- 比较两个用户相似度
- 找最相似用户
- 推荐电影
- 导出 SQLite SQL 脚本

推荐测试用户：
- `101`
- `102`
- `103`

## 3. 手动测试顺序

建议按下面顺序测试，最容易覆盖主要功能。

### 测试 1：显示全部电影

菜单输入：

```text
3
```

预期：
- 能显示当前所有电影
- 不崩溃

### 测试 2：按标题搜索

菜单输入：

```text
2
Interstellar
```

预期：
- 能找到 `Interstellar`

### 测试 3：显示全部用户

菜单输入：

```text
7
```

预期：
- 能显示所有用户

### 测试 4：显示全部评分

菜单输入：

```text
10
```

预期：
- 能显示所有评分记录

### 测试 5：找最相似用户

菜单输入：

```text
11
101
```

预期：
- 能输出与 `101` 最相似的用户
- 不出现空指针或崩溃

### 测试 6：比较两个用户相似度

菜单输入：

```text
12
101
102
```

预期：
- 输出 `Common movies`
- 输出 `Score difference sum`
- 输出 `Similarity`

### 测试 7：推荐电影

菜单输入：

```text
13
101
2
3
```

预期：
- 能输出推荐电影列表
- 当前样例数据下，至少应能推荐出 `Interstellar`

### 测试 8：添加用户

菜单输入：

```text
6
201
TestUser
test@example.com
```

预期：
- 输出 `User added successfully.`

### 测试 9：添加电影

菜单输入：

```text
1
20
Test Movie
Drama
2024
```

预期：
- 输出 `Movie added successfully.`

### 测试 10：添加评分

菜单输入：

```text
8
20
201
4.5
```

预期：
- 输出 `Rating added successfully.`

### 测试 11：查看某电影评分

菜单输入：

```text
9
20
```

预期：
- 能看到刚刚新增的评分记录

### 测试 12：导出 SQL 脚本

菜单输入：

```text
15
```

预期：
- 输出 `Movie SQL export saved to data/movies_export.sql`
- 生成的 SQL 包含 `CREATE TABLE` 和 `INSERT INTO`

### 测试 13：退出并保存

菜单输入：

```text
0
```

预期：
- 输出 `Data saved successfully.`
- 程序正常结束

## 4. 自动输入测试

项目里还提供了一份自动输入文件：

- `test_materials/auto_menu_input.txt`

可以这样跑：

```bash
./main < test_materials/auto_menu_input.txt
```

它会自动执行：
- 显示电影
- 比较相似度
- 做推荐
- 导出 SQL 脚本
- 退出保存

## 5. 替换测试数据

如果你想用更完整的数据测推荐逻辑，可以用：

- `test_materials/alt_data/movies.csv`
- `test_materials/alt_data/users.csv`
- `test_materials/alt_data/ratings.csv`

使用方法：

1. 先备份当前正式数据

```bash
cp data/movies.csv data/movies.csv.bak
cp data/users.csv data/users.csv.bak
cp data/ratings.csv data/ratings.csv.bak
```

2. 替换成测试数据

```bash
cp test_materials/alt_data/movies.csv data/movies.csv
cp test_materials/alt_data/users.csv data/users.csv
cp test_materials/alt_data/ratings.csv data/ratings.csv
```

3. 测试完成后恢复

```bash
mv data/movies.csv.bak data/movies.csv
mv data/users.csv.bak data/users.csv
mv data/ratings.csv.bak data/ratings.csv
```

## 6. 重点边界情况

建议额外测试这些情况：

### 边界 1：搜索不存在的电影

输入：

```text
2
NotExistingMovie
```

预期：
- 输出 `Movie not found.`

### 边界 2：给不存在的用户评分

输入：

```text
7
1
999
5
```

预期：
- 输出失败提示

### 边界 3：非法分数

输入：

```text
7
1
101
10
```

预期：
- 输出失败提示

### 边界 4：没有评分记录的用户做推荐

先添加一个没打过分的新用户，再执行推荐。

预期：
- 输出空推荐或提示
- 程序不崩溃

## 7. 交作业前最终检查

交作业前建议至少做一次：

```bash
make clean
make
./movie_recommender < test_materials/auto_menu_input.txt
```

如果这三步都正常，说明整体结构基本稳定。
