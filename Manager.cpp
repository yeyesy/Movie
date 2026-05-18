#include "Manager.h"

#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>

namespace {
const std::string kMoviesFile = "data/movies.csv";
const std::string kUsersFile = "data/users.csv";
const std::string kRatingsFile = "data/ratings.csv";
}

bool Manager::loadAllData() {
    // 第9周: 程序启动时先把三个 CSV 文件全部读入内存。
    bool moviesLoaded = movieManager.loadFromFile(kMoviesFile);
    bool usersLoaded = userManager.loadFromFile(kUsersFile);
    bool ratingsLoaded = ratingManager.loadFromFile(kRatingsFile);

    movieManager.resetRatings();

    if (ratingsLoaded) {
        // 评分文件读入后，再把分数重新累计到 Movie 对象中。
        std::ifstream ratingFile(kRatingsFile);
        if (ratingFile.is_open()) {
            std::string line;
            std::getline(ratingFile, line);

            while (std::getline(ratingFile, line)) {
                if (line.empty()) {
                    continue;
                }

                std::stringstream ss(line);
                std::string token;

                std::getline(ss, token, ',');
                int movieId = std::stoi(token);
                std::getline(ss, token, ',');
                int userId = std::stoi(token);
                std::getline(ss, token, ',');
                double score = std::stod(token);

                Movie* movie = movieManager.findMovieById(movieId);
                if (movie != nullptr && userManager.findUserById(userId) != nullptr) {
                    movie->addRating(score);
                }
            }
            ratingFile.close();
        }
    }

    if (moviesLoaded && usersLoaded && ratingsLoaded) {
        std::cout << "Data loaded successfully." << std::endl;
        return true;
    }

    std::cout << "Data loading failed." << std::endl;
    return false;
}

bool Manager::saveAllData() const {
    // 第9周: 退出程序前把当前内存数据写回 CSV。
    bool moviesSaved = movieManager.saveToFile(kMoviesFile);
    bool usersSaved = userManager.saveToFile(kUsersFile);
    bool ratingsSaved = ratingManager.saveToFile(kRatingsFile);

    if (moviesSaved && usersSaved && ratingsSaved) {
        std::cout << "Data saved successfully." << std::endl;
        return true;
    }

    std::cout << "Data saving failed." << std::endl;
    return false;
}

void Manager::showMenu() const {
    std::cout << "\n=== Movie Recommender ===" << std::endl;
    std::cout << "[ Movie ]" << std::endl;
    std::cout << "1. Add movie" << std::endl;
    std::cout << "2. Search by title" << std::endl;
    std::cout << "3. Show all movies" << std::endl;
    std::cout << "4. Show movies sorted by rating" << std::endl;
    std::cout << "[ User ]" << std::endl;
    std::cout << "5. Add user" << std::endl;
    std::cout << "6. Show all users" << std::endl;
    std::cout << "[ Rating ]" << std::endl;
    std::cout << "7. Add rating" << std::endl;
    std::cout << "8. Show ratings for a movie" << std::endl;
    std::cout << "9. Show all ratings" << std::endl;
    std::cout << "10. Find most similar user" << std::endl;
    std::cout << "11. Reload CSV files" << std::endl;
    std::cout << "0. Save and exit" << std::endl;
    std::cout << "Select > ";
}

void Manager::run() {
    loadAllData();

    int choice = 0;
    while (true) {
        showMenu();

        if (!(std::cin >> choice)) {
            // 第5周: 非法输入时先清理输入流状态，再继续菜单循环。
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter a valid number." << std::endl;
            continue;
        }

        if (choice == 0) {
            // 第9周: 退出前先保存，保证下次运行还能恢复数据。
            saveAllData();
            std::cout << "Goodbye!" << std::endl;
            break;
        }

        if (choice == 1) {
            // 第7周: 电影添加工作交给专门的 MovieManager 处理。
            // 第2周: 标题和类型使用 string，方便输入含文本的数据。
            int movieId = 0;
            int releaseYear = 0;
            std::string title;
            std::string genre;

            std::cout << "Movie ID: ";
            std::cin >> movieId;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Title: ";
            std::getline(std::cin, title);
            std::cout << "Genre: ";
            std::getline(std::cin, genre);
            std::cout << "Release year: ";
            std::cin >> releaseYear;

            if (movieManager.addMovie(Movie(movieId, title, genre, releaseYear))) {
                std::cout << "Movie added successfully." << std::endl;
            } else {
                std::cout << "Failed to add movie. Check duplicate movie ID." << std::endl;
            }
        } else if (choice == 2) {
            // 带空格标题要用 getline()，不能只用 cin >> title。
            std::string title;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Movie title: ";
            std::getline(std::cin, title);

            Movie* movie = movieManager.findMovieByTitle(title);
            if (movie == nullptr) {
                std::cout << "Movie not found." << std::endl;
            } else {
                std::cout << *movie << std::endl;
            }
        } else if (choice == 3) {
            // 第4周: 这里展示的是 vector 中当前保存的全部电影对象。
            movieManager.showAllMovies();
        } else if (choice == 4) {
            movieManager.showMoviesSortedByRating();
        } else if (choice == 5) {
            // 用户单独由 UserManager 管理，避免和电影逻辑混在一起。
            int userId = 0;
            std::string name;
            std::string email;

            std::cout << "User ID: ";
            std::cin >> userId;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Name: ";
            std::getline(std::cin, name);
            std::cout << "Email: ";
            std::getline(std::cin, email);

            if (userManager.addUser(User(userId, name, email))) {
                std::cout << "User added successfully." << std::endl;
            } else {
                std::cout << "Failed to add user. Check duplicate user ID." << std::endl;
            }
        } else if (choice == 6) {
            userManager.showAllUsers();
        } else if (choice == 7) {
            // 评分要同时依赖电影存在、用户存在、分数合法这三个条件。
            int movieId = 0;
            int userId = 0;
            double score = 0.0;

            std::cout << "Movie ID: ";
            std::cin >> movieId;
            std::cout << "User ID: ";
            std::cin >> userId;
            std::cout << "Score (1.0 ~ 5.0): ";
            std::cin >> score;

            if (ratingManager.addRating(movieId, userId, score, movieManager, userManager)) {
                std::cout << "Rating added successfully." << std::endl;
            } else {
                std::cout << "Failed to add rating. Check movie ID, user ID, or score." << std::endl;
            }
        } else if (choice == 8) {
            int movieId = 0;
            std::cout << "Movie ID: ";
            std::cin >> movieId;
            ratingManager.showRatingsForMovie(movieId, movieManager);
        } else if (choice == 9) {
            ratingManager.showAllRatings();
        } else if (choice == 10) {
            // 第10周:
            // 输入一个目标用户 ID，找出和他最相似的用户。
            int targetUserId = 0;
            std::cout << "Target User ID: ";
            std::cin >> targetUserId;

            double bestSimilarity = -101.0;
            int bestUserId = ratingManager.findMostSimilarUser(targetUserId, bestSimilarity);

            if (bestUserId == -1) {
                std::cout << "Could not find a comparable user." << std::endl;
            } else {
                // 把“最相似用户”和对应分数一起输出，便于验证算法结果。
                std::cout << "User " << targetUserId
                          << " and most similar user: User " << bestUserId
                          << " (similarity " << bestSimilarity << ")" << std::endl;
            }
        } else if (choice == 11) {
            loadAllData();
        } else {
            std::cout << "Invalid menu number." << std::endl;
        }
    }
}
