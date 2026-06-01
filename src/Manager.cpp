#include "Manager.h"

#include <iostream>
#include <limits>
#include <stdexcept>

#include "ProjectConstants.h"

namespace {
const std::string kMoviesFile = "data/movies.csv";
const std::string kUsersFile = "data/users.csv";
const std::string kRatingsFile = "data/ratings.csv";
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

    // W12 重构重点:
    // 以前这里会在 ratingManager.loadFromFile() 之后，再重新打开 ratings.csv。
    // 这会造成重复文件 I/O，也让 loadAllData() 同时负责“读文件”和“重新解析 CSV”。
    //
    // 现在的设计:
    // 1. RatingManager 专门负责读取 ratings.csv。
    // 2. Manager 只使用 ratingManager.getRatings() 中已经加载好的数据。
    // 3. loadAllData() 的责任更清楚: 统筹加载，并把评分同步到 Movie 对象。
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
        bool moviesSaved = movieManager.saveToFile(kMoviesFile);
        bool usersSaved = userManager.saveToFile(kUsersFile);
        bool ratingsSaved = ratingManager.saveToFile(kRatingsFile);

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
    // 第10周 2차시:
    // 不只是找“谁最像我”，还要能显式比较任意两个人，
    // 这样更方便验证 similarity 公式和中间值。
    std::cout << "11. Compare two users similarity" << std::endl;
    std::cout << "12. Recommend movies for user" << std::endl;
    std::cout << "13. Reload CSV files" << std::endl;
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

            double bestSimilarity = ProjectConstants::INITIAL_BEST_SIMILARITY;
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
            // 第10周 2차시:
            // 直接比较两个用户，打印出“共同电影数 / 评分差总和 / 最终相似度”。
            //
            // 这正好对应课件里调试时最关心的三个量:
            // - commonCount
            // - scoreDiffSum
            // - similarity
            //
            // 如果最终结果不对，先看前两个值是否已经错了，
            // 就能快速判断问题是在“匹配逻辑”还是“最终公式”。
            int userId1 = 0;
            int userId2 = 0;

            std::cout << "First User ID: ";
            std::cin >> userId1;
            std::cout << "Second User ID: ";
            std::cin >> userId2;

            SimilarityResult result = ratingManager.compareUsers(userId1, userId2);
            if (result.similarity == ProjectConstants::NO_COMMON_MOVIE_SIMILARITY) {
                // 返回 -100 代表没有共同评分电影，无法比较。
                std::cout << "These users have no common rated movies." << std::endl;
            } else {
                // 这里故意把中间值也输出，
                // 是为了让程序本身就具备“可解释、可验证”的特性。
                std::cout << "Common movies: " << result.commonCount << std::endl;
                std::cout << "Score difference sum: " << result.scoreDiffSum << std::endl;
                std::cout << "Similarity: " << result.similarity << std::endl;
            }
        } else if (choice == 12) {
            int targetUserId = 0;
            int k = ProjectConstants::DEFAULT_SIMILAR_USER_COUNT;
            int n = ProjectConstants::DEFAULT_RECOMMENDATION_COUNT;

            std::cout << "Target User ID: ";
            std::cin >> targetUserId;
            std::cout << "How many similar users to use (K): ";
            std::cin >> k;
            std::cout << "How many movies to recommend (N): ";
            std::cin >> n;

            std::vector<Movie> recommendedMovies = recommender.recommend(targetUserId, k, n);

            if (recommendedMovies.empty()) {
                std::cout << "No recommendation result available." << std::endl;
            } else {
                std::cout << "\n--- Recommended Movies ---" << std::endl;
                for (const auto& movie : recommendedMovies) {
                    std::cout << movie << std::endl;
                }
            }
        } else if (choice == 13) {
            loadAllData();
        } else {
            std::cout << "Invalid menu number." << std::endl;
        }
    }
}
