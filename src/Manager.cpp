#include "Manager.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

#include "DatabaseExporter.h"
#include "ProjectConstants.h"

namespace {
const std::string kMoviesFile = "data/movies.csv";
const std::string kUsersFile = "data/users.csv";
const std::string kRatingsFile = "data/ratings.csv";

// Week14 Code Review:
// 메뉴 번호도 의미가 있는 숫자이므로 이름 있는 상수로 분리했습니다.
// 이렇게 하면 handleMenuChoice()에서 case 12 같은 숫자만 보고
// "12가 무슨 기능이지?"라고 추측하지 않아도 됩니다.
constexpr int MENU_SAVE_AND_EXIT = 0;
constexpr int MENU_ADD_MOVIE = 1;
constexpr int MENU_SEARCH_MOVIE = 2;
constexpr int MENU_SHOW_MOVIES = 3;
constexpr int MENU_SORT_MOVIES = 4;
constexpr int MENU_FILTER_MOVIES_BY_GENRE = 5;
constexpr int MENU_ADD_USER = 6;
constexpr int MENU_SHOW_USERS = 7;
constexpr int MENU_ADD_RATING = 8;
constexpr int MENU_SHOW_RATINGS_FOR_MOVIE = 9;
constexpr int MENU_SHOW_ALL_RATINGS = 10;
constexpr int MENU_FIND_SIMILAR_USER = 11;
constexpr int MENU_COMPARE_USERS = 12;
constexpr int MENU_RECOMMEND_MOVIES = 13;
constexpr int MENU_RELOAD_DATA = 14;
constexpr int MENU_EXPORT_MOVIES_SQL = 15;
}

Manager::Manager()
    : recommender(movieManager, ratingManager) {}

bool Manager::loadAllData() {
    // 第9周: 程序启动时先把三个 CSV 文件全部读入内存。
    try {
        movieManager.loadFromFile(kMoviesFile);
        userManager.loadFromFile(kUsersFile);
        ratingManager.loadFromFile(kRatingsFile);
    } catch (const std::exception& e) {
        // W12 异常处理:
        // 文件打不开属于严重错误，BaseManager 会 throw runtime_error。
        // 这里统一 catch，避免程序直接崩溃，并把错误原因显示给用户。
        std::cout << "Data loading failed: " << e.what() << std::endl;
        return false;
    }

    movieManager.resetRatings();

    // W12/Week14 重构重点:
    // RatingManager 已经把 ratings.csv 读进内存，所以这里直接复用 getRatings()。
    // 这样 Manager 不需要重新打开同一个 CSV，职责更清楚，也减少重复代码。
    for (const auto& rating : ratingManager.getRatings()) {
        Movie* movie = movieManager.findMovieById(rating.getMId());
        if (movie != nullptr && userManager.findUserById(rating.getUId()) != nullptr) {
            movie->addRating(rating.getScore());
        }
    }

    std::cout << "Data loaded successfully." << std::endl;
    return true;
}

bool Manager::saveAllData() const {
    // 第9周: 退出程序前把当前内存数据写回 CSV。
    try {
        const bool moviesSaved = movieManager.saveToFile(kMoviesFile);
        const bool usersSaved = userManager.saveToFile(kUsersFile);
        const bool ratingsSaved = ratingManager.saveToFile(kRatingsFile);

        if (!moviesSaved || !usersSaved || !ratingsSaved) {
            std::cout << "Data saving failed." << std::endl;
            return false;
        }

        std::cout << "Data saved successfully." << std::endl;
        return true;
    } catch (const std::exception& e) {
        // W12 异常处理:
        // 保存失败时不要静默失败，要把原因报告出来。
        std::cout << "Data saving failed: " << e.what() << std::endl;
        return false;
    }
}

bool Manager::readInt(const std::string& prompt, int& value) const {
    std::cout << prompt;
    if (std::cin >> value) {
        return true;
    }

    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Invalid input. Please enter a number." << std::endl;
    return false;
}

bool Manager::readDouble(const std::string& prompt, double& value) const {
    std::cout << prompt;
    if (std::cin >> value) {
        return true;
    }

    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Invalid input. Please enter a number." << std::endl;
    return false;
}

void Manager::showMenu() const {
    std::cout << "\n=== Movie Recommender ===" << std::endl;
    std::cout << "[ Movie ]" << std::endl;
    std::cout << "1. Add movie" << std::endl;
    std::cout << "2. Search by title" << std::endl;
    std::cout << "3. Show all movies" << std::endl;
    std::cout << "4. Show movies sorted by rating" << std::endl;
    std::cout << "5. Filter movies by genre" << std::endl;
    std::cout << "[ User ]" << std::endl;
    std::cout << "6. Add user" << std::endl;
    std::cout << "7. Show all users" << std::endl;
    std::cout << "[ Rating ]" << std::endl;
    std::cout << "8. Add rating" << std::endl;
    std::cout << "9. Show ratings for a movie" << std::endl;
    std::cout << "10. Show all ratings" << std::endl;
    std::cout << "11. Find most similar user" << std::endl;
    std::cout << "12. Compare two users similarity" << std::endl;
    std::cout << "13. Recommend movies for user" << std::endl;
    std::cout << "14. Reload CSV files" << std::endl;
    std::cout << "15. Export movies to SQL script" << std::endl;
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

        // Week14 重构重点:
        // run() 只负责“显示菜单 -> 读取选择 -> 分发处理”。
        // 每个菜单功能的细节交给独立 handle 函数，符合单一责任原则。
        if (!handleMenuChoice(choice)) {
            break;
        }
    }
}

bool Manager::handleMenuChoice(int choice) {
    switch (choice) {
        case MENU_SAVE_AND_EXIT:
            saveAllData();
            std::cout << "Goodbye!" << std::endl;
            return false;
        case MENU_ADD_MOVIE:
            handleAddMovie();
            return true;
        case MENU_SEARCH_MOVIE:
            handleSearchMovieByTitle();
            return true;
        case MENU_SHOW_MOVIES:
            movieManager.showAllMovies();
            return true;
        case MENU_SORT_MOVIES:
            movieManager.showMoviesSortedByRating();
            return true;
        case MENU_FILTER_MOVIES_BY_GENRE:
            handleFilterMoviesByGenre();
            return true;
        case MENU_ADD_USER:
            handleAddUser();
            return true;
        case MENU_SHOW_USERS:
            userManager.showAllUsers();
            return true;
        case MENU_ADD_RATING:
            handleAddRating();
            return true;
        case MENU_SHOW_RATINGS_FOR_MOVIE:
            handleShowRatingsForMovie();
            return true;
        case MENU_SHOW_ALL_RATINGS:
            ratingManager.showAllRatings();
            return true;
        case MENU_FIND_SIMILAR_USER:
            handleFindMostSimilarUser();
            return true;
        case MENU_COMPARE_USERS:
            handleCompareUsers();
            return true;
        case MENU_RECOMMEND_MOVIES:
            handleRecommendMovies();
            return true;
        case MENU_RELOAD_DATA:
            loadAllData();
            return true;
        case MENU_EXPORT_MOVIES_SQL:
            handleExportMoviesToSql();
            return true;
        default:
            std::cout << "Invalid menu number." << std::endl;
            return true;
    }
}

void Manager::handleAddMovie() {
    // 第7周: 电影添加工作交给专门的 MovieManager 处理。
    int movieId = 0;
    int releaseYear = 0;
    std::string title;
    std::string genre;

    if (!readInt("Movie ID: ", movieId)) {
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Title: ";
    std::getline(std::cin, title);
    std::cout << "Genre: ";
    std::getline(std::cin, genre);
    if (!readInt("Release year: ", releaseYear)) {
        return;
    }

    if (movieManager.addMovie(Movie(movieId, title, genre, releaseYear))) {
        std::cout << "Movie added successfully." << std::endl;
    } else {
        std::cout << "Failed to add movie. Check duplicate movie ID." << std::endl;
    }
}

void Manager::handleSearchMovieByTitle() {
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
}

void Manager::handleFilterMoviesByGenre() const {
    // Week14 扩展功能:
    // 输入一个 genre，只显示该类型电影。
    // 这不会改变 movies vector 本身，也不会影响 saveToFile() 的 CSV 顺序。
    std::string genre;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Genre: ";
    std::getline(std::cin, genre);

    movieManager.showMoviesByGenre(genre);
}

void Manager::handleAddUser() {
    int userId = 0;
    std::string name;
    std::string email;

    if (!readInt("User ID: ", userId)) {
        return;
    }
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
}

void Manager::handleAddRating() {
    // 评分要同时依赖电影存在、用户存在、分数合法这三个条件。
    int movieId = 0;
    int userId = 0;
    double score = 0.0;

    if (!readInt("Movie ID: ", movieId)) {
        return;
    }
    if (!readInt("User ID: ", userId)) {
        return;
    }
    if (!readDouble("Score (1.0 ~ 5.0): ", score)) {
        return;
    }

    if (ratingManager.addRating(movieId, userId, score, movieManager, userManager)) {
        std::cout << "Rating added successfully." << std::endl;
    } else {
        std::cout << "Failed to add rating. Check movie ID, user ID, or score." << std::endl;
    }
}

void Manager::handleShowRatingsForMovie() const {
    int movieId = 0;
    if (!readInt("Movie ID: ", movieId)) {
        return;
    }
    ratingManager.showRatingsForMovie(movieId, movieManager);
}

void Manager::handleFindMostSimilarUser() const {
    int targetUserId = 0;
    if (!readInt("Target User ID: ", targetUserId)) {
        return;
    }

    double bestSimilarity = ProjectConstants::INITIAL_BEST_SIMILARITY;
    int bestUserId = ratingManager.findMostSimilarUser(targetUserId, bestSimilarity);

    if (bestUserId == -1) {
        std::cout << "Could not find a comparable user." << std::endl;
    } else {
        std::cout << "User " << targetUserId
                  << " and most similar user: User " << bestUserId
                  << " (similarity " << bestSimilarity << ")" << std::endl;
    }
}

void Manager::handleCompareUsers() const {
    int userId1 = 0;
    int userId2 = 0;

    if (!readInt("First User ID: ", userId1)) {
        return;
    }
    if (!readInt("Second User ID: ", userId2)) {
        return;
    }

    SimilarityResult result = ratingManager.compareUsers(userId1, userId2);
    if (result.similarity == ProjectConstants::NO_COMMON_MOVIE_SIMILARITY) {
        std::cout << "These users have no common rated movies." << std::endl;
    } else {
        std::cout << "Common movies: " << result.commonCount << std::endl;
        std::cout << "Score difference sum: " << result.scoreDiffSum << std::endl;
        std::cout << "Similarity: " << result.similarity << std::endl;
    }
}

void Manager::handleRecommendMovies() const {
    int targetUserId = 0;
    int k = ProjectConstants::DEFAULT_SIMILAR_USER_COUNT;
    int n = ProjectConstants::DEFAULT_RECOMMENDATION_COUNT;

    if (!readInt("Target User ID: ", targetUserId)) {
        return;
    }
    if (!readInt("How many similar users to use (K): ", k)) {
        return;
    }
    if (!readInt("How many movies to recommend (N): ", n)) {
        return;
    }

    if (k <= 0 || n <= 0) {
        std::cout << "K and N must be positive numbers." << std::endl;
        return;
    }

    std::vector<Movie> recommendedMovies = recommender.recommend(targetUserId, k, n);

    if (recommendedMovies.empty()) {
        std::cout << "No recommendation result available." << std::endl;
        return;
    }

    std::cout << "\n--- Recommended Movies ---" << std::endl;
    for (const auto& movie : recommendedMovies) {
        std::cout << movie << std::endl;
    }
}

void Manager::handleExportMoviesToSql() const {
    const std::string filename = "data/movies_export.sql";

    try {
        DatabaseExporter::exportMoviesToSql(filename, movieManager);
        std::cout << "Movie SQL export saved to " << filename << std::endl;
        std::cout << "Run with: sqlite3 movies.db < " << filename << std::endl;
    } catch (const std::exception& e) {
        std::cout << "SQL export failed: " << e.what() << std::endl;
    }
}
