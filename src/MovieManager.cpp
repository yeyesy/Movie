#include "MovieManager.h"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <sstream>

bool MovieManager::loadFromFile(const std::string& filename) {
    std::ifstream file;
    if (!openInputFile(file, filename)) {
        return false;
    }

    movies.clear();

    std::string line;
    int lineNumber = 1;
    std::getline(file, line);  // CSV header skip

    while (std::getline(file, line)) {
        lineNumber++;
        if (line.empty()) {
            continue;
        }

        // 第2周: string 是更自然的文本处理方式。
        // 第9周/M3 新增语法点: stringstream
        //
        // 使用方法:
        // 1. 先用 getline(file, line) 读取 CSV 的一整行。
        // 2. 再把 line 放进 stringstream ss(line)。
        // 3. 最后用 getline(ss, token, ',') 按逗号逐个取字段。
        //
        // 为什么这样设计?
        // - 文件读取和字段拆分分成两步，逻辑更清楚。
        // - 一整行 CSV 先存在 line 中，方便 debug 时直接打印检查。
        // - 比手动查找逗号位置更简单，适合 M3 文件 I/O 要求。
        //
        // M3 答辩重点:
        // 当前实现是“简化版 CSV parser”，假设电影标题和类型中不包含逗号。
        // 例如下面这种数据可以正常解析:
        //   1,Inception,Sci-Fi,2010
        //
        // 但是如果标题本身包含逗号，例如:
        //   2,Avengers, Endgame,Action,2019
        // 程序会把 Avengers 和 Endgame 当成两个不同字段，导致解析错位。
        //
        // 解决方法有两种:
        // 1. 简单方案: 把 CSV 分隔符从 ',' 改成 '|'
        //    例如 2|Avengers, Endgame|Action|2019
        // 2. 正式方案: 使用引号规则解析 CSV
        //    例如 2,"Avengers, Endgame",Action,2019
        //    parser 需要识别引号内部的逗号不是分隔符。
        //
        // M3 当前版本采用简单假设，重点展示文件读取、stringstream、
        // Manager 结构和推荐功能；但我知道标题含逗号是一个 edge case。
        try {
            std::stringstream ss(line);
            std::string token;
            std::string title;
            std::string genre;

            if (!std::getline(ss, token, ',')) {
                throw std::invalid_argument("missing movie id");
            }
            int id = std::stoi(token);
            if (!std::getline(ss, title, ',')) {
                throw std::invalid_argument("missing movie title");
            }
            if (!std::getline(ss, genre, ',')) {
                throw std::invalid_argument("missing movie genre");
            }
            if (!std::getline(ss, token, ',')) {
                throw std::invalid_argument("missing release year");
            }
            int year = std::stoi(token);

            addMovie(Movie(id, title, genre, year));
        } catch (const std::exception& e) {
            // W12 异常处理:
            // CSV 文件本身能打开，但某一行格式坏掉时，不应该让整个程序崩溃。
            // 这里跳过坏行并继续读取后面的正常数据。
            std::cerr << "Skipping invalid movie CSV line "
                      << lineNumber << ": " << e.what() << std::endl;
        }
    }

    file.close();
    return true;
}

bool MovieManager::saveToFile(const std::string& filename) const {
    std::ofstream file;
    if (!openOutputFile(file, filename)) {
        return false;
    }

    // 第9周/M3 新增语法点: ofstream
    //
    // ofstream 用来“写文件”，这里把内存中的 movies vector 保存回 CSV。
    // 为什么 saveToFile() 是 const?
    // - 保存文件只读取 movies 的内容，不应该改变 MovieManager 的状态。
    // - const 可以把这个设计意图交给编译器检查。
    //
    // CSV 保存时先写 header，再逐行写数据。
    file << "id,title,genre,year\n";
    for (const auto& movie : movies) {
        // M3 新增/强化语法点: range-based for + const auto&
        //
        // const auto& movie 表示:
        // - auto: 让编译器自动推断 movie 的类型是 Movie。
        // - &: 不复制 Movie 对象，提高效率。
        // - const: 这里只读取电影信息，不允许修改 movie。
        file << movie.getId() << ","
             << movie.getTitle() << ","
             << movie.getGenre() << ","
             << movie.getReleaseYear() << "\n";
    }

    file.close();
    return true;
}

std::size_t MovieManager::size() const {
    return movies.size();
}

bool MovieManager::addMovie(const Movie& movie) {
    // 第5周: 先检查再插入，避免重复数据进入 vector。
    if (findMovieById(movie.getId()) != nullptr) {
        return false;
    }
    // 第4周: 使用 vector 作为动态容器保存电影对象。
    movies.push_back(movie);
    return true;
}

Movie* MovieManager::findMovieById(int movieId) {
    for (auto& movie : movies) {
        if (movie.getId() == movieId) {
            return &movie;
        }
    }
    return nullptr;
}

const Movie* MovieManager::findMovieById(int movieId) const {
    for (const auto& movie : movies) {
        if (movie.getId() == movieId) {
            return &movie;
        }
    }
    return nullptr;
}

Movie* MovieManager::findMovieByTitle(const std::string& title) {
    for (auto& movie : movies) {
        if (movie.getTitle() == title) {
            return &movie;
        }
    }
    return nullptr;
}

std::vector<Movie> MovieManager::filterByGenre(const std::string& genre) const {
    std::vector<Movie> result;

    // Week14 扩展功能: std::copy_if + lambda
    //
    // copy_if 的作用:
    // - 遍历 movies 中的每一部电影。
    // - 只把满足条件的电影复制到 result。
    //
    // back_inserter(result) 的作用:
    // - 每找到一部符合条件的电影，就自动 result.push_back(movie)。
    //
    // [&genre](const Movie& movie) 是 lambda:
    // - [&genre] 捕获外部输入的 genre，用来和电影类型比较。
    // - const Movie& 避免复制 Movie，同时保证不会修改电影对象。
    //
    // 为什么这样设计?
    // - 这是 Week14 课件推荐的现代 C++ 写法。
    // - 比手写 for + if 更能展示 STL algorithm 的使用。
    // - 原始 movies 不会被改变，只产生一个筛选结果。
    std::copy_if(movies.begin(), movies.end(),
                 std::back_inserter(result),
                 [&genre](const Movie& movie) {
                     return movie.getGenre() == genre;
                 });

    return result;
}

void MovieManager::showAllMovies() const {
    std::cout << "\n--- Movie List ---" << std::endl;
    if (movies.empty()) {
        std::cout << "No movies found." << std::endl;
        return;
    }

    for (const auto& movie : movies) {
        // 第4周: range-based for 是遍历 vector 的常用写法。
        std::cout << movie << std::endl;
    }
}

void MovieManager::showMoviesByGenre(const std::string& genre) const {
    std::cout << "\n--- Movies In Genre: " << genre << " ---" << std::endl;

    std::vector<Movie> filteredMovies = filterByGenre(genre);
    if (filteredMovies.empty()) {
        std::cout << "No movies found for this genre." << std::endl;
        return;
    }

    // Week13/Week14:
    // 这里只展示筛选结果，不修改 result，也不修改 MovieManager 内部 movies。
    // 所以使用 const auto&，避免复制 Movie 对象。
    for (const auto& movie : filteredMovies) {
        std::cout << movie << std::endl;
    }
}

void MovieManager::showMoviesSortedByRating() const {
    std::cout << "\n--- Movies Sorted By Rating ---" << std::endl;
    if (movies.empty()) {
        std::cout << "No movies found." << std::endl;
        return;
    }

    // M3 答辩重点:
    // 这里没有直接 sort(movies.begin(), movies.end())，而是先复制一份 sortedMovies。
    // 原因是 sort 会改变 vector 本身的顺序；如果直接排序 movies，
    // 之后 saveToFile() 被调用时，CSV 文件也会按照排序后的顺序保存。
    //
    // 当前实现选择“只为了显示而排序”:
    // 1. movies 原本的存储顺序保持不变。
    // 2. saveToFile() 保存 CSV 时仍然按照原来的 movies 顺序输出。
    // 3. showMoviesSortedByRating() 只影响屏幕显示，不影响真实数据。
    //
    // 如果老师问 “sortByRating() 是永久排序吗，CSV 也会改变吗？”
    // 可以回答:
    // 当前代码不是永久排序，因为我排序的是 movies 的副本 sortedMovies。
    // 因此这里只显示排序结果，不会改变 movies，也不会改变 CSV 保存顺序。
    std::vector<Movie> sortedMovies = movies;
    // M2 -> M3 相关语法点: std::sort
    //
    // sort(begin, end) 会重新排列容器中的元素。
    // 这里直接使用 Movie::operator< 的比较规则排序。
    //
    // 为什么先复制再 sort?
    // - sort 会改变 vector 的顺序。
    // - 为了只影响显示，不影响原始数据和 CSV 保存顺序，所以排序副本。
    std::sort(sortedMovies.begin(), sortedMovies.end());

    for (auto it = sortedMovies.rbegin(); it != sortedMovies.rend(); ++it) {
        // rbegin()/rend():
        // 这里从后往前遍历，因为 operator< 默认从低到高排序，
        // 反向输出就可以显示“评分从高到低”的结果。
        std::cout << *it << std::endl;
    }
}

void MovieManager::resetRatings() {
    // 第9周: 重新加载 ratings.csv 前，先清空旧的评分统计。
    for (auto& movie : movies) {
        movie.resetRatings();
    }
}

std::vector<Movie>& MovieManager::getMovies() {
    return movies;
}

const std::vector<Movie>& MovieManager::getMovies() const {
    return movies;
}
