# M4 Presentation Script + Demo Scenario

这份发表稿根据 `week14_extension_and_presentation_1.pptx` 调整，结构对应 Week14 课件中的 **10 分钟 발표 구성**：

```text
0:00-0:30  인사 및 주제 소개
0:30-1:30  프로젝트 개요
1:30-3:30  시스템 아키텍처
3:30-6:30  핵심 기능 시연
6:30-8:30  기술적 도전 / 코드 품질
8:30-9:30  확장 기능
9:30-10:00 Q&A 유도
```

---

## 0. 演示前准备

### 终端准备

```bash
cd /Users/yeye/c++/m3_7
make clean
make
./main
```

### 自动 Demo 备用命令

```bash
printf '3\n5\nSci-Fi\n12\n101\n102\n13\n101\n3\n5\n15\n0\n' | ./main
```

这个命令会自动执行：

```text
3  显示所有电影
5  按 Sci-Fi 类型筛选电影
12 比较用户 101 和 102 的相似度
13 给用户 101 推荐电影
15 导出 SQLite SQL 脚本
0  保存并退出
```

---

## 1. 0:00-0:30 开场

### 韩语发表稿

```text
안녕하세요. 저는 C++로 영화 추천 시스템을 구현했습니다.

오늘 발표에서는 프로젝트 구조, 추천 알고리즘,
그리고 Week14에서 추가한 장르 필터 기능을 실제 실행 화면과 함께 보여드리겠습니다.
```

### 中文理解

```text
大家好，我实现了一个 C++ 电影推荐系统。
今天会介绍项目结构、推荐算法，以及 Week14 加入的类型筛选功能，并现场演示。
```

### 现场展示提示

- 打开 `README.md`，用课程对应表快速介绍项目整体。
- 打开 `src/main.cpp`，说明入口只创建 `Manager` 并调用 `run()`。

---

## 2. 0:30-1:30 项目概述

### 韩语发表稿

```text
이 프로젝트는 영화, 사용자, 평점 데이터를 CSV 파일에서 읽어오고,
사용자 간 유사도를 계산해서 특정 사용자에게 영화를 추천하는 프로그램입니다.

M1에서는 Movie, User 같은 데이터 클래스를 만들었고,
M2에서는 Manager 시스템과 메뉴를 구성했습니다.
M3에서는 파일 입출력, 예외 처리, 유사도 계산과 추천 알고리즘을 구현했습니다.
M4를 준비하면서 코드 리뷰 기준에 맞게 리팩토링하고,
확장 기능으로 장르 필터와 SQLite SQL export 기능을 추가했습니다.
```

### 中文理解

```text
项目从 CSV 读取电影、用户、评分数据，然后根据用户相似度推荐电影。
M1 是数据类，M2 是 Manager 和菜单，M3 是文件读写和推荐算法，M4 做重构和类型筛选扩展。
```

### 现场展示提示

- 打开 `src/Manager.cpp`，展示 `loadAllData()` 和 `showMenu()`。
- 打开 `include/Manager.h`，说明菜单功能被拆成多个 `handle...()` 函数。

---

## 3. 1:30-3:30 系统架构

### 韩语发表稿

```text
프로젝트 구조는 include, src, data 폴더로 나누었습니다.

include에는 헤더 파일이 있고, src에는 실제 구현 cpp 파일이 있습니다.
data에는 movies.csv, users.csv, ratings.csv가 있습니다.

Movie, User, Rating 클래스는 각각 하나의 영화, 사용자, 평점을 표현합니다.
MovieManager는 영화 데이터를 관리하고,
UserManager는 사용자 데이터를 관리하고,
RatingManager는 평점 데이터를 관리합니다.

Recommender는 추천 알고리즘을 담당하고,
SimilarityCalculator는 사용자 간 유사도를 계산합니다.
Manager 클래스는 전체 메뉴와 프로그램 흐름을 제어합니다.
```

### 中文理解

```text
include 放头文件，src 放实现文件，data 放 CSV。
Movie/User/Rating 是数据类。
MovieManager/UserManager/RatingManager 管理数据。
Recommender 负责推荐，SimilarityCalculator 负责相似度，Manager 控制菜单。
```

### 现场展示提示

- 打开 `include/MovieManager.h`、`include/UserManager.h`、`include/RatingManager.h`，说明三个 Manager 的职责。
- 打开 `src/MovieManager.cpp`，展示 `loadFromFile()` 和 `saveToFile()`。
- 打开 `src/Recommender.cpp`，说明推荐算法单独放在 `Recommender` 类中。

---

## 4. Demo 数据说明

### 当前电影

```text
1 Parasite      Thriller 2019
2 Inception     Sci-Fi   2010
3 Interstellar  Sci-Fi   2014
4 La La Land    Musical  2016
5 Arrival       Sci-Fi   2016
```

### 当前用户

```text
101 Alice
102 Bob
103 Charlie
104 Dana
```

### 重点关系

```text
Alice(101) 和 Bob(102) 共同评价过 Parasite 和 Inception。
所以比较 101 和 102 时，会得到 common movies = 2。
```

---

## 5. 3:30-6:30 核心功能 시연

Week14 课件强调：**시연은 미리 준비하라**。下面是固定 demo 路线，不建议现场临时乱输入。

---

### Demo Step 1. 显示所有电影

#### 输入

```text
3
```

#### 预期输出

```text
Parasite
Inception
Interstellar
La La Land
Arrival
```

#### 韩语发表稿

```text
먼저 전체 영화 목록을 출력하겠습니다.

MovieManager는 vector<Movie>로 영화 데이터를 관리합니다.
출력할 때는 const auto&를 사용해서 Movie 객체를 불필요하게 복사하지 않습니다.
```

#### 现场展示提示

- 打开 `src/MovieManager.cpp`，展示 `showAllMovies()`。
- 指出电影列表保存在 `vector<Movie>` 中，输出时使用 `const auto&` 避免复制。

---

### Demo Step 2. 比较两个用户相似度

#### 输入

```text
12
101
102
```

#### 预期输出

```text
Common movies: 2
Score difference sum: 1
Similarity: 19
```

#### 韩语发表稿

```text
이제 101번 사용자와 102번 사용자의 유사도를 비교하겠습니다.

SimilarityCalculator는 두 사용자가 공통으로 평가한 영화를 찾고,
평점 차이의 합을 계산합니다.

현재 공식은 다음과 같습니다.
similarity = commonCount * 10 - scoreDiffSum

따라서 commonCount가 2이고 scoreDiffSum이 1이면,
similarity는 19가 됩니다.
```

#### 中文理解

```text
101 和 102 共同评价 2 部电影，评分差总和是 1。
相似度 = 2 * 10 - 1 = 19。
这符合 Week14 里“用数字说话”的发表建议。
```

#### 现场展示提示

- 打开 `src/SimilarityCalculator.cpp`，展示 `calculateDetailed()`。
- 重点指 `commonCount`、`scoreDiffSum` 和公式 `commonCount * 10.0 - scoreDiffSum`。

---

### Demo Step 3. 推荐电影

#### 输入

```text
13
101
3
5
```

#### 输入含义

```text
目标用户: 101
参考相似用户数 K: 3
推荐电影数量 N: 5
```

#### 预期输出

```text
[Timer] findSimilarUsers: ... us
[Timer] recommend: ... us
Interstellar
```

#### 韩语发表稿

```text
이번에는 101번 사용자에게 영화를 추천하겠습니다.

Recommender는 먼저 목표 사용자의 평점 기록을 가져오고,
다른 사용자들과 유사도를 비교합니다.

그 다음 유사한 사용자가 높게 평가했지만,
목표 사용자가 아직 보지 않은 영화를 후보로 선택합니다.

이미 본 영화는 set<int> watchedMovieIds로 제외하고,
후보 영화 점수는 map<int, double> movieScores에 누적합니다.
마지막으로 점수순으로 정렬해서 상위 N개의 영화를 추천합니다.
```

#### 现场展示提示

- 打开 `src/Recommender.cpp`，先展示 `findSimilarUsers()`。
- 再展示 `recommend()`，重点看 `set<int> watchedMovieIds`、`map<int, double> movieScores` 和排序部分。
- 如果时间不够，只展示 `recommend()`，因为它最能说明核心算法。

### Demo Step 4. Week15 SQL 导出

#### 输入

```text
15
```

#### 预期输出

```text
Movie SQL export saved to data/movies_export.sql
Run with: sqlite3 movies.db < data/movies_export.sql
```

#### 韩语发表稿

```text
마지막으로 Week15 데이터베이스 수업 내용을 반영해서,
현재 CSV 기반 영화 데이터를 SQLite에서 실행할 수 있는 SQL 스크립트로 내보냅니다.

CSV를 메인 저장 방식으로 유지해서 프로젝트는 안정적으로 실행하고,
DatabaseExporter 클래스에서 CREATE TABLE과 INSERT INTO 문을 생성합니다.
```

#### 中文理解

```text
这里没有强制依赖 sqlite3 라이브러리，所以评测环境也能编译。
但导出的 SQL 文件体现了 Week15 中 CSV 到数据库表结构的过渡。
```

#### 现场展示提示

- 打开 `src/DatabaseExporter.cpp`，展示 `exportMoviesToSql()`。
- 指出它生成 `CREATE TABLE`、`INSERT INTO`，并用 `escapeSqlText()` 处理单引号。
- 如果老师问菜单入口，回到 `src/Manager.cpp` 的 `handleExportMoviesToSql()`。

---

## 6. 6:30-8:30 技术적 도전 / 코드 품질

### 韩语发表稿

```text
코드 품질을 높이기 위해 Week14의 코드 리뷰 체크리스트를 적용했습니다.

첫째, 함수 하나가 한 가지 일만 하도록 리팩토링했습니다.
기존에는 Manager::run() 함수 안에 여러 메뉴 기능이 모두 들어 있었지만,
지금은 handleAddMovie(), handleAddUser(), handleRecommendMovies()처럼
각 메뉴 기능을 별도 함수로 분리했습니다.

둘째, 의미 있는 숫자는 constexpr 상수로 분리했습니다.
예를 들어 메뉴 번호와 추천 기본값을 이름 있는 상수로 관리해서
magic number를 줄였습니다.

셋째, const correctness와 const reference를 사용했습니다.
객체를 수정하지 않는 함수에는 const를 붙이고,
큰 객체나 문자열은 const&로 전달해서 불필요한 복사를 줄였습니다.

넷째, 파일 입출력에는 예외 처리를 적용했습니다.
파일을 열 수 없는 경우 runtime_error를 던지고,
Manager에서 catch해서 프로그램이 갑자기 종료되지 않도록 했습니다.
```

### 中文理解

```text
这里对应 Week14 的 code review checklist：
函数职责单一、magic number 去除、const correctness、const&、异常处理。
```

### 现场展示提示

- 打开 `src/Manager.cpp`，展示 `handleMenuChoice()`，说明菜单分发被集中管理。
- 打开 `include/ProjectConstants.h`，展示推荐默认值和特殊相似度常量。
- 打开 `src/Manager.cpp` 的 `readInt()`、`readDouble()`，说明输入错误不会让程序崩溃。

---

## 7. Week13 性能测量说明

### 韩语发表稿

```text
Week13 내용으로 chrono 기반 Timer 클래스도 추가했습니다.

Timer는 RAII 방식으로 동작합니다.
객체가 생성될 때 시간을 기록하고,
함수가 끝나서 객체가 소멸될 때 실행 시간을 출력합니다.

Recommender::recommend()와 findSimilarUsers()에 Timer를 적용해서
추천 알고리즘의 실행 시간을 microseconds 단위로 확인할 수 있습니다.

또한 Makefile에 -O2 옵션을 추가해서 컴파일러 최적화를 적용했습니다.
```

### 现场展示提示

- 打开 `include/Timer.h`，展示构造函数开始计时、析构函数输出时间。
- 打开 `src/Recommender.cpp`，指出 `Timer timer("recommend")` 和 `Timer timer("findSimilarUsers")`。
- 打开 `Makefile`，指出 `CXXFLAGS` 中的 `-O2`。

---

## 8. 8:30-9:30 확장 기능: 장르 필터

### 입력

```text
5
Sci-Fi
```

### 预期输出

```text
Inception
Interstellar
Arrival
```

### 韩语发表稿

```text
Week14 확장 기능으로 장르 필터를 추가했습니다.

메뉴에서 5번을 선택하고 Sci-Fi를 입력하면,
genre가 Sci-Fi인 영화만 출력됩니다.

이 기능은 MovieManager::filterByGenre()에서 구현했습니다.
std::copy_if와 lambda를 사용해서 movies 벡터 중 조건에 맞는 영화만
새로운 vector에 복사합니다.

이 확장 기능은 Week14의 네 가지 원칙을 따랐습니다.
기존 M3 추천 기능을 망가뜨리지 않고,
작게 시작해서 하나의 기능만 추가하고,
동작을 확인한 뒤 기존 메뉴와 함께 사용할 수 있도록 했습니다.
```

### 中文理解

```text
这是 Week14 扩展功能。
用 copy_if + lambda 实现类型筛选。
不破坏原推荐功能，符合“작게 시작해서 점진적으로”的原则。
```

### 现场展示提示

- 打开 `src/MovieManager.cpp` 的 `filterByGenre()`。
- 指出 `std::copy_if`、`std::back_inserter` 和 lambda 条件 `movie.getGenre() == genre`。
- 回到程序界面输入 `5` 和 `Sci-Fi` 展示运行结果。

---

## 9. 9:30-10:00 结尾与 Q&A 引导

### 韩语发表稿

```text
정리하겠습니다.

이 프로젝트에서는 C++의 클래스 설계, 캡슐화, 상속,
STL vector, map, set, lambda, 파일 입출력, 예외 처리,
추천 알고리즘, 성능 측정까지 종합적으로 사용했습니다.

M4를 준비하면서 장르 필터 기능을 추가했고,
Manager 코드를 리팩토링해서 유지보수성을 높였습니다.

이상으로 발표를 마치겠습니다. 질문 받겠습니다.
```

### 中文理解

```text
总结项目用到的 C++ 技术，并引导 Q&A。
```

### 现场展示提示

- 最后回到 `README.md`，用课程对应表总结：CSV、异常处理、推荐算法、性能测量、扩展功能、SQL 导出。
- 如果老师追问具体实现，再按问题打开对应文件：相似度看 `SimilarityCalculator.cpp`，推荐看 `Recommender.cpp`，SQL 看 `DatabaseExporter.cpp`。

---

## 10. 现场备用自动 Demo 命令

如果现场紧张，可以直接运行：

```bash
printf '3\n5\nSci-Fi\n12\n101\n102\n13\n101\n3\n5\n0\n' | ./main
```

注意：如果你决定严格按 PPT 时间顺序，建议手动演示顺序为：

```text
3  显示所有电影
12 比较相似度
13 推荐电影
5  展示扩展功能 genre filter
0  保存退出
```

---

## 11. Killer Questions 准备

### Q1. 为什么成员变量是 private？

```text
캡슐화를 위해 private으로 설정했습니다.
외부에서 데이터를 직접 수정하지 못하게 하고,
addMovie(), findMovieById() 같은 함수로만 접근하도록 했습니다.
```

### Q2. BaseManager에서 어떤 함수를 virtual로 만들었고, 왜인가요?

```text
loadFromFile(), saveToFile(), size()를 virtual 함수로 만들었습니다.
모든 Manager가 파일 입출력과 size 기능을 가져야 하기 때문에,
BaseManager에서 공통 인터페이스로 정의했습니다.
```

### Q3. 为什么 BaseManager 的析构函数是 virtual？

```text
BaseManager는 부모 클래스이고 virtual 함수가 있기 때문에,
소멸자도 virtual로 두는 것이 안전합니다.
나중에 BaseManager 포인터로 자식 객체를 삭제할 때
자식 클래스의 소멸자까지 올바르게 호출되도록 하기 위해서입니다.
```

### Q4. 为什么用 vector，不用 list 或 array？

```text
영화, 사용자, 평점 데이터는 개수가 고정되어 있지 않기 때문에 array보다 vector가 적합합니다.
또한 대부분 순차 탐색을 하기 때문에 vector가 캐시 친화적이고 사용하기 간단합니다.
list는 중간 삽입/삭제가 많을 때 유리하지만, 이 프로젝트에서는 그런 작업이 많지 않습니다.
```

### Q5. 为什么用 map 和 set？

```text
set은 이미 본 영화 ID를 저장해서 중복 추천을 막기 위해 사용했습니다.
map은 movieId와 추천 점수를 연결해서 후보 영화 점수를 누적하기 위해 사용했습니다.
```

### Q6. lambda 用在哪里？为什么？

```text
장르 필터에서 std::copy_if와 함께 lambda를 사용했습니다.
lambda를 사용하면 genre가 일치하는지 확인하는 조건을 함수 안에서 바로 표현할 수 있습니다.
또한 정렬에서도 pair의 second 값을 기준으로 비교하기 위해 lambda를 사용했습니다.
```

### Q7. 어떤 예외 처리 전략을 썼나요?

```text
파일을 열 수 없는 경우에는 runtime_error를 던지고,
Manager에서 catch해서 오류 메시지를 출력합니다.
CSV의 특정 줄이 잘못된 경우에는 전체 프로그램을 멈추지 않고,
그 줄만 건너뛰고 나머지 데이터를 계속 읽도록 했습니다.
```

### Q8. 유사도 계산 식을 설명해주세요.

```text
similarity = commonCount * 10 - scoreDiffSum 입니다.
공통으로 평가한 영화가 많을수록 similarity가 커지고,
평점 차이가 클수록 similarity가 작아집니다.
```

### Q9. 영화가 1만 개로 늘어나면 어디가 느려질까요?

```text
사용자가 많아지면 모든 사용자와 유사도를 비교하는 부분이 느려질 수 있습니다.
또한 findByUser()가 매번 ratings 전체를 탐색하기 때문에 병목이 될 수 있습니다.
개선하려면 userId별 rating 목록을 map으로 미리 인덱싱할 수 있습니다.
```

### Q10. 모르면 어떻게 답할까?

```text
좋은 질문입니다. 그 부분까지는 아직 완전히 구현하지 못했지만,
데이터가 커질 경우 map이나 unordered_map으로 인덱싱해서
탐색 시간을 줄이는 방식으로 개선할 수 있다고 생각합니다.
```

---

## 12. 발표 전 체크리스트

```text
make clean && make 성공
./main 실행 성공
Demo 입력 순서 1번 이상 연습
GitHub에 최신 코드 push
DEMO_SCENARIO.md / PRESENTATION_SCRIPT.md 확인
질문 5개 이상 답변 준비
```
