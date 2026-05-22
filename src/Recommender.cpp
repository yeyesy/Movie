#include "Recommender.h"

#include <algorithm>
#include <map>
#include <set>
#include <utility>
#include <vector>

#include "SimilarityCalculator.h"

Recommender::Recommender(MovieManager& movieManager, RatingManager& ratingManager)
    : movieManager(movieManager), ratingManager(ratingManager) {}

double Recommender::calculateSimilarity(int userId1, int userId2) const {
    // 先把两个用户各自的评分列表取出来，
    // 再把“相似度公式”这件事交给 SimilarityCalculator 处理。
    std::vector<Rating> ratingsA = ratingManager.findByUser(userId1);
    std::vector<Rating> ratingsB = ratingManager.findByUser(userId2);
    return SimilarityCalculator::calculate(ratingsA, ratingsB);
}

std::vector<std::pair<int, double>> Recommender::findSimilarUsers(int targetUserId, int k) const {
    std::vector<std::pair<int, double>> similarities;
    std::vector<Rating> myRatings = ratingManager.findByUser(targetUserId);

    // 没有评分记录时，无法建立相似用户列表。
    if (myRatings.empty()) {
        return similarities;
    }

    // 遍历系统里所有出现过评分的用户，逐个和目标用户比较。
    for (int otherUserId : ratingManager.getAllUserIds()) {
        if (otherUserId == targetUserId) {
            // 自己和自己不比较。
            continue;
        }

        double similarity = calculateSimilarity(targetUserId, otherUserId);

        // 过滤掉“完全无法比较”的用户。
        if (similarity > -100.0) {
            similarities.push_back({otherUserId, similarity});
        }
    }

    // 第11周:
    // 用 sort + lambda 按相似度从高到低排序。
    std::sort(similarities.begin(), similarities.end(),
              [](const std::pair<int, double>& a, const std::pair<int, double>& b) {
                  return a.second > b.second;
              });

    // 如果实际可比较用户比 K 少，就只保留现有数量。
    if (static_cast<int>(similarities.size()) > k) {
        similarities.resize(k);
    }

    return similarities;
}

std::vector<Movie> Recommender::recommend(int targetUserId, int k, int n, double minScore) const {
    std::vector<Movie> recommendations;
    std::vector<Rating> myRatings = ratingManager.findByUser(targetUserId);

    // Edge case 1:
    // 目标用户没有任何评分，无法进行协同过滤推荐。
    if (myRatings.empty()) {
        return recommendations;
    }

    std::vector<std::pair<int, double>> similarUsers = findSimilarUsers(targetUserId, k);

    // Edge case 2:
    // 没有可用的相似用户时，直接返回空结果。
    if (similarUsers.empty()) {
        return recommendations;
    }

    // 第11周:
    // 用 set 保存“目标用户已经看过的电影”，后面快速排除。
    std::set<int> watchedMovieIds;
    for (const auto& rating : myRatings) {
        watchedMovieIds.insert(rating.getMId());
    }

    // movieScores:
    // movieId -> 推荐分数
    //
    // 这里采用“相似度 * 平分”的简单加权累积方式。
    // 也就是:
    // 某个相似用户越像目标用户、给某部电影分越高，
    // 这部电影累积到的推荐分数就越高。
    std::map<int, double> movieScores;

    for (const auto& similarUser : similarUsers) {
        int otherUserId = similarUser.first;
        double similarity = similarUser.second;

        // 取出该相似用户自己的全部评分记录。
        std::vector<Rating> otherRatings = ratingManager.findByUser(otherUserId);
        for (const auto& rating : otherRatings) {
            int movieId = rating.getMId();

            // 已经看过的电影不再推荐。
            if (watchedMovieIds.find(movieId) != watchedMovieIds.end()) {
                continue;
            }

            // 只把相似用户“评价较高”的电影纳入候选。
            if (rating.getScore() < minScore) {
                continue;
            }

            // 第11周:
            // 用 map<movieId, score> 按电影累积推荐分。
            movieScores[movieId] += similarity * rating.getScore();
        }
    }

    // map 默认按 key 排序，所以要转成 vector<pair> 再按分数排序。
    std::vector<std::pair<int, double>> sortedScores(movieScores.begin(), movieScores.end());
    std::sort(sortedScores.begin(), sortedScores.end(),
              [](const std::pair<int, double>& a, const std::pair<int, double>& b) {
                  return a.second > b.second;
              });

    for (const auto& scoreEntry : sortedScores) {
        const Movie* movie = movieManager.findMovieById(scoreEntry.first);
        if (movie != nullptr) {
            // 把找到的电影对象拷贝进结果列表，供菜单直接展示。
            recommendations.push_back(*movie);
        }

        // Edge case 3:
        // 候选电影可能很多，但只返回前 N 部即可。
        if (static_cast<int>(recommendations.size()) >= n) {
            break;
        }
    }

    // Edge case 4:
    // 如果最终推荐数量不足 N，就“有多少返回多少”。
    return recommendations;
}
