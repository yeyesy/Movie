#include "RatingManager.h"

#include <iostream>
#include <stdexcept>
#include <sstream>

#include "ProjectConstants.h"

bool RatingManager::loadFromFile(const std::string& filename) {
    std::ifstream file;
    if (!openInputFile(file, filename)) {
        return false;
    }

    ratings.clear();

    std::string line;
    int lineNumber = 1;
    std::getline(file, line);  // CSV header skip

    while (std::getline(file, line)) {
        lineNumber++;
        if (line.empty()) {
            continue;
        }

        try {
            // 第2周: 先把一整行当成 string，再逐个拆分字段。
            // CSV 格式: movieId,userId,score
            std::stringstream ss(line);
            std::string token;
            int movieId = 0;
            int userId = 0;
            double score = 0.0;

            if (!std::getline(ss, token, ',')) {
                throw std::invalid_argument("missing movie id");
            }
            movieId = std::stoi(token);
            if (!std::getline(ss, token, ',')) {
                throw std::invalid_argument("missing user id");
            }
            userId = std::stoi(token);
            if (!std::getline(ss, token, ',')) {
                throw std::invalid_argument("missing score");
            }
            score = std::stod(token);

            if (score < ProjectConstants::MIN_RATING_SCORE ||
                score > ProjectConstants::MAX_RATING_SCORE) {
                throw std::out_of_range("score is outside valid range");
            }

            ratings.emplace_back(movieId, userId, score);
        } catch (const std::exception& e) {
            // W12 异常处理:
            // ratings.csv 中一行坏掉时，只跳过坏行，继续加载其他评分。
            std::cerr << "Skipping invalid rating CSV line "
                      << lineNumber << ": " << e.what() << std::endl;
        }
    }

    file.close();
    return true;
}

bool RatingManager::saveToFile(const std::string& filename) const {
    std::ofstream file;
    if (!openOutputFile(file, filename)) {
        return false;
    }

    file << "movieId,userId,score\n";
    for (const auto& rating : ratings) {
        file << rating.getMId() << ","
             << rating.getUId() << ","
             << rating.getScore() << "\n";
    }

    file.close();
    return true;
}

std::size_t RatingManager::size() const {
    return ratings.size();
}

bool RatingManager::addRating(int movieId, int userId, double score,
                              MovieManager& movieManager,
                              const UserManager& userManager) {
    Movie* movie = movieManager.findMovieById(movieId);
    const User* user = userManager.findUserById(userId);

    if (movie == nullptr || user == nullptr) {
        return false;
    }

    if (score < ProjectConstants::MIN_RATING_SCORE ||
        score > ProjectConstants::MAX_RATING_SCORE) {
        return false;
    }

    // 评分记录和电影平均分必须一起更新，数据才会一致。
    // 第4周: vector::emplace_back 直接在容器中构造对象。
    ratings.emplace_back(movieId, userId, score);
    movie->addRating(score);
    return true;
}

std::vector<Rating> RatingManager::findByUser(int userId) const {
    std::vector<Rating> result;

    // 遍历全部评分记录，只挑出属于该 userId 的那些记录。
    for (const auto& rating : ratings) {
        if (rating.getUId() == userId) {
            result.push_back(rating);
        }
    }

    return result;
}

const std::vector<Rating>& RatingManager::getRatings() const {
    return ratings;
}

std::vector<int> RatingManager::getAllUserIds() const {
    std::vector<int> userIds;

    // 从 ratings 中提取所有出现过的用户 ID。
    // 这里用最直接的方式去重，当前数据规模小，足够清晰。
    for (const auto& rating : ratings) {
        bool exists = false;
        for (int savedId : userIds) {
            if (savedId == rating.getUId()) {
                exists = true;
                break;
            }
        }

        if (!exists) {
            userIds.push_back(rating.getUId());
        }
    }

    return userIds;
}

int RatingManager::findMostSimilarUser(int targetUserId, double& bestSimilarity) const {
    // 先取出目标用户自己的评分记录。
    std::vector<Rating> targetRatings = findByUser(targetUserId);

    // 如果目标用户根本没有评分，就无法做相似度比较。
    if (targetRatings.empty()) {
        bestSimilarity = ProjectConstants::NO_COMMON_MOVIE_SIMILARITY;
        return -1;
    }

    int bestUserId = -1;

    // 初始值设得比“无法比较”的 -100 更小，方便第一次比较时直接更新。
    bestSimilarity = ProjectConstants::INITIAL_BEST_SIMILARITY;

    // 遍历所有其他用户，逐个计算相似度，保留最大值。
    for (int otherUserId : getAllUserIds()) {
        if (otherUserId == targetUserId) {
            // 自己和自己不比。
            continue;
        }

        std::vector<Rating> otherRatings = findByUser(otherUserId);
        double similarity = SimilarityCalculator::calculate(targetRatings, otherRatings);

        // 经典“找最大值”模式。
        if (similarity > bestSimilarity) {
            bestSimilarity = similarity;
            bestUserId = otherUserId;
        }
    }

    return bestUserId;
}

SimilarityResult RatingManager::compareUsers(int userId1, int userId2) const {
    // 先分别取出两个用户的评分列表。
    // 这一步把“读取数据”和“计算相似度”分开，职责更清楚。
    std::vector<Rating> user1Ratings = findByUser(userId1);
    std::vector<Rating> user2Ratings = findByUser(userId2);

    // 直接复用 SimilarityCalculator 的详细版本。
    return SimilarityCalculator::calculateDetailed(user1Ratings, user2Ratings);
}

void RatingManager::showAllRatings() const {
    std::cout << "\n--- Rating List ---" << std::endl;
    if (ratings.empty()) {
        std::cout << "No ratings found." << std::endl;
        return;
    }

    for (const auto& rating : ratings) {
        rating.display();
    }
}

void RatingManager::showRatingsForMovie(int movieId, const MovieManager& movieManager) const {
    const Movie* movie = movieManager.findMovieById(movieId);
    if (movie == nullptr) {
        std::cout << "Movie not found." << std::endl;
        return;
    }

    std::cout << "\n--- Ratings For " << movie->getTitle() << " ---" << std::endl;

    bool found = false;
    for (const auto& rating : ratings) {
        if (rating.getMId() == movieId) {
            rating.display();
            found = true;
        }
    }

    if (!found) {
        std::cout << "No ratings found for this movie." << std::endl;
    }
}
