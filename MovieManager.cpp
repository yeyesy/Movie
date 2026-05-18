#include "MovieManager.h"

#include <algorithm>
#include <sstream>

bool MovieManager::loadFromFile(const std::string& filename) {
    std::ifstream file;
    if (!openInputFile(file, filename)) {
        return false;
    }

    movies.clear();

    std::string line;
    std::getline(file, line);  // CSV header skip

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        // 第2周: string 是更自然的文本处理方式。
        // 第9周: 先整行读取，再用 stringstream 按 ',' 解析 CSV。
        std::stringstream ss(line);
        std::string token;
        std::string title;
        std::string genre;

        std::getline(ss, token, ',');
        int id = std::stoi(token);
        std::getline(ss, title, ',');
        std::getline(ss, genre, ',');
        std::getline(ss, token, ',');
        int year = std::stoi(token);

        addMovie(Movie(id, title, genre, year));
    }

    file.close();
    return true;
}

bool MovieManager::saveToFile(const std::string& filename) const {
    std::ofstream file;
    if (!openOutputFile(file, filename)) {
        return false;
    }

    // 第9周: CSV 保存时先写 header，再逐行写数据。
    file << "id,title,genre,year\n";
    for (const auto& movie : movies) {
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

void MovieManager::showMoviesSortedByRating() const {
    std::cout << "\n--- Movies Sorted By Rating ---" << std::endl;
    if (movies.empty()) {
        std::cout << "No movies found." << std::endl;
        return;
    }

    std::vector<Movie> sortedMovies = movies;
    // 第6周: 这里直接使用 Movie::operator< 的比较规则排序。
    std::sort(sortedMovies.begin(), sortedMovies.end());

    for (auto it = sortedMovies.rbegin(); it != sortedMovies.rend(); ++it) {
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
