# M4 Demo Scenario

这份文件用于 M4 最终发表时的现场演示。目标是让演示过程稳定、清楚，并且能自然说明 M1 到 M4 的技术成长。

---

## 1. Demo 目标

本项目是一个 C++ 电影推荐系统。它可以读取 CSV 数据，管理电影、用户和评分，并根据用户相似度推荐电影。

发表时可以用一句话介绍:

```text
저는 영화, 사용자, 평점 데이터를 CSV에서 읽어오고,
사용자 간 유사도를 계산해서 영화를 추천하는 C++ 영화 추천 시스템을 구현했습니다.
```

中文意思:

```text
我实现了一个 C++ 电影推荐系统，可以从 CSV 读取电影、用户、评分数据，并根据用户相似度推荐电影。
```

---

## 2. 演示前准备

在终端进入项目目录:

```bash
cd /Users/yeye/c++/m3_7
```

重新编译:

```bash
make clean
make
```

运行:

```bash
./main
```

如果编译成功，说明 `Makefile`、`src/`、`include/` 结构正常。

---

## 3. 当前演示数据

电影数据来自:

```text
data/movies.csv
```

当前有 5 部电影:

```text
1 Parasite      Thriller 2019
2 Inception     Sci-Fi   2010
3 Interstellar  Sci-Fi   2014
4 La La Land    Musical  2016
5 Arrival       Sci-Fi   2016
```

用户数据来自:

```text
data/users.csv
```

当前用户:

```text
101 Alice
102 Bob
103 Charlie
104 Dana
```

评分数据来自:

```text
data/ratings.csv
```

关键演示关系:

```text
Alice(101) 和 Bob(102) 共同评价过 Parasite 和 Inception。
所以比较 101 和 102 时，会得到 common movies = 2。
```

---

## 4. 推荐演示流程

### Step 1. 启动程序

命令:

```bash
./main
```

预期输出:

```text
Data loaded successfully.
=== Movie Recommender ===
```

讲解:

```text
프로그램 시작 시 movies.csv, users.csv, ratings.csv를 읽어서
MovieManager, UserManager, RatingManager에 데이터를 로드합니다.
```

---

### Step 2. 展示所有电影

输入:

```text
3
```

预期效果:

```text
显示所有电影列表
```

讲解:

```text
MovieManager가 vector<Movie>로 영화 데이터를 관리하고,
showAllMovies()에서 const auto&로 복사 없이 출력합니다.
```

---

### Step 3. 展示 Week14 扩展功能: 按类型筛选电影

输入:

```text
5
Sci-Fi
```

预期输出:

```text
Inception
Interstellar
Arrival
```

讲解:

```text
Week14 확장 기능으로 장르 필터를 추가했습니다.
MovieManager::filterByGenre()에서 std::copy_if와 lambda를 사용해서
genre가 Sci-Fi인 영화만 골라냅니다.
```

中文说明:

```text
这里展示的是 Week14 扩展功能。代码用 std::copy_if + lambda 筛选 genre 等于 Sci-Fi 的电影。
这个功能不会改变原始 movies vector，只返回筛选结果。
```

---

### Step 4. 比较两个用户的相似度

输入:

```text
12
101
102
```

预期输出:

```text
Common movies: 2
Score difference sum: 1
Similarity: 19
```

讲解:

```text
SimilarityCalculator는 두 사용자가 공통으로 평가한 영화를 찾고,
공통 영화 수와 평점 차이의 합을 이용해서 similarity를 계산합니다.
공식은 commonCount * 10 - scoreDiffSum 입니다.
```

中文说明:

```text
101 和 102 共同评价了两部电影，评分差总和是 1。
所以相似度 = 2 * 10 - 1 = 19。
```

---

### Step 5. 给用户推荐电影

输入:

```text
13
101
3
5
```

含义:

```text
目标用户: 101
参考相似用户数 K: 3
推荐电影数量 N: 5
```

预期输出:

```text
[Timer] findSimilarUsers: ... us
[Timer] recommend: ... us
Interstellar
```

讲解:

```text
Recommender는 먼저 101번 사용자와 비슷한 사용자를 찾고,
그 사용자가 높게 평가했지만 101번 사용자가 아직 보지 않은 영화를 추천합니다.
Week13 내용으로 Timer 클래스를 추가해서 recommend() 실행 시간도 측정합니다.
```

中文说明:

```text
推荐算法先找相似用户，再从相似用户喜欢的电影中排除目标用户已经看过的电影。
Timer 输出说明我使用 chrono 测量了推荐函数的运行时间。
```

---

### Step 6. 展示 Week15 数据库方向: SQL 导出

输入:

```text
15
```

预期输出:

```text
Movie SQL export saved to data/movies_export.sql
Run with: sqlite3 movies.db < data/movies_export.sql
```

讲解:

```text
Week15에서는 CSV의 한계와 SQLite를 배웠습니다.
이 프로젝트는 CSV를 기본 저장 방식으로 유지하면서,
현재 영화 데이터를 SQLite에서 실행할 수 있는 SQL 스크립트로 내보냅니다.
```

中文说明:

```text
这里展示从 CSV 到数据库的过渡思想。导出的 SQL 包含表结构和 INSERT 数据，
但不强制链接 sqlite3 库，所以项目仍然可以在普通评测环境中稳定编译。
```

---

### Step 7. 保存并退出

输入:

```text
0
```

预期输出:

```text
Data saved successfully.
Goodbye!
```

讲解:

```text
프로그램 종료 전에 saveToFile()을 호출해서 현재 데이터를 CSV로 저장합니다.
```

---

## 5. 一次性自动演示输入

如果现场紧张，可以用下面命令自动跑完整 demo:

```bash
printf '3\n5\nSci-Fi\n12\n101\n102\n13\n101\n3\n5\n0\n' | ./main
```

这个脚本会依次执行:

```text
3  显示所有电影
5  按 Sci-Fi 筛选电影
12 比较用户 101 和 102
13 给用户 101 推荐电影
0  保存并退出
```

---

## 6. M4 发表台词结构

### 0:00 - 0:30 项目介绍

```text
안녕하세요. 저는 C++로 영화 추천 시스템을 구현했습니다.
이 시스템은 영화, 사용자, 평점 데이터를 CSV에서 읽어오고,
사용자 간 유사도를 계산해서 영화를 추천합니다.
```

### 0:30 - 2:00 구조 설명

```text
Movie, User, Rating은 데이터 클래스입니다.
MovieManager, UserManager, RatingManager는 각각 데이터를 관리합니다.
Recommender는 추천 알고리즘을 담당하고,
SimilarityCalculator는 사용자 간 유사도 계산을 담당합니다.
```

### 2:00 - 6:00 功能演示

```text
먼저 전체 영화 목록을 보여드리겠습니다.
다음으로 Week14 확장 기능인 장르 필터를 보여드리겠습니다.
마지막으로 사용자 101번에게 영화를 추천해보겠습니다.
```

### 6:00 - 8:00 技术重点

```text
M3에서는 파일 I/O, 예외 처리, 추천 알고리즘을 구현했습니다.
Week13 내용으로 chrono 기반 Timer를 추가해서 추천 알고리즘 시간을 측정했습니다.
Week14 내용으로 Manager의 긴 메뉴 함수를 handle 함수들로 분리하고,
장르 필터 기능을 추가했습니다.
```

### 8:00 - 10:00 总结和 Q&A

```text
이 프로젝트를 통해 클래스 설계, STL, 파일 입출력, 예외 처리,
추천 알고리즘, 성능 측정까지 연결해서 구현해볼 수 있었습니다.
질문 받겠습니다.
```

---

## 7. 备用说明

如果老师问为什么加入 genre filter:

```text
Week14에서 확장 기능 예시로 장르 필터가 제시되었고,
기존 추천 시스템을 망가뜨리지 않고 작은 기능부터 점진적으로 확장하기 위해 추가했습니다.
```

如果老师问为什么用 `copy_if`:

```text
std::copy_if는 조건에 맞는 원소만 복사하는 STL 알고리즘입니다.
lambda로 genre 비교 조건을 직접 표현할 수 있어서 코드가 짧고 명확합니다.
```

如果老师问性能测量:

```text
Timer 클래스는 chrono와 RAII를 사용합니다.
함수 시작 시 Timer 객체가 생성되고, 함수가 끝날 때 소멸자에서 시간을 출력합니다.
early return이 있어도 자동으로 측정됩니다.
```
