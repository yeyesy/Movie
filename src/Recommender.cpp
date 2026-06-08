#include "Recommender.h"

#include <algorithm>
#include <map>
#include <set>
#include <utility>
#include <vector>

#include "ProjectConstants.h"
#include "SimilarityCalculator.h"
#include "Timer.h"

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
    // Week13 Performance:
    // 用 Timer 测量“寻找相似用户”这一步的耗时。
    // Timer 是 RAII 对象，函数结束或 early return 时会自动输出时间。
    Timer timer("findSimilarUsers");

    // M2 -> M3 新增语法点: vector<pair<int, double>>
    //
    // similarities 中每个元素保存一位用户和他的相似度:
    // - first  = otherUserId
    // - second = similarity
    //
    // 为什么不用两个 vector 分别保存 userId 和 similarity?
    // - pair 可以保证一个 userId 永远和它对应的 similarity 绑在一起。
    // - 排序时移动的是整个 pair，不会发生 ID 和分数错位。
    std::vector<std::pair<int, double>> similarities;
    std::vector<Rating> myRatings = ratingManager.findByUser(targetUserId);

    // 没有评分记录时，无法建立相似用户列表。
    if (myRatings.empty()) {
        return similarities;
    }

    // M2 -> M3 新增/强化语法点: range-based for
    //
    // for (int otherUserId : ratingManager.getAllUserIds())
    // 表示把所有用户 ID 一个一个取出来。
    //
    // 为什么这样写?
    // - 比传统 for 循环更简洁。
    // - 这里不需要下标，只需要每个 userId 本身。
    //
    // 遍历系统里所有出现过评分的用户，逐个和目标用户比较。
    for (int otherUserId : ratingManager.getAllUserIds()) {
        if (otherUserId == targetUserId) {
            // 自己和自己不比较。
            continue;
        }

        double similarity = calculateSimilarity(targetUserId, otherUserId);

        // 过滤掉“完全无法比较”的用户。
        if (similarity > ProjectConstants::NO_COMMON_MOVIE_SIMILARITY) {
            similarities.push_back({otherUserId, similarity});
        }
    }

    // M2 -> M3 新增语法点: sort + lambda
    //
    // sort 默认不知道 pair<int,double> 应该按 first 还是 second 排。
    // 所以这里用 lambda 自定义比较规则:
    //   a.second > b.second
    // 意思是“相似度更高的排前面”。
    //
    // 为什么这样设计?
    // - 推荐算法需要先找到最相似的用户。
    // - lambda 可以把排序规则直接写在使用处，代码更直观。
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
    // Week13 Performance:
    // recommend() 是推荐系统最核心的函数，适合用 chrono 测量性能。
    // 输出单位是 microseconds，方便观察小数据集下的耗时。
    Timer timer("recommend");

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

    // M2 -> M3 新增语法点: set
    //
    // set<int> watchedMovieIds 用来保存目标用户已经评分过的 movieId。
    // set 的特点:
    // - 不保存重复值。
    // - find() 可以快速判断某个 movieId 是否存在。
    //
    // 为什么这样设计?
    // - 推荐系统不能推荐用户已经看过的电影。
    // - 用 set 查询是否看过，比每次遍历 vector 更清楚。
    std::set<int> watchedMovieIds;
    for (const auto& rating : myRatings) {
        watchedMovieIds.insert(rating.getMId());
    }

    // M2 -> M3 新增语法点: map
    //
    // movieScores 的结构是:
    //   movieId -> 推荐分数
    //
    // map<int, double> 可以把“电影 ID”和“累积分数”绑定起来。
    //
    // 这里采用“相似度 * 平分”的简单加权累积方式。
    // 也就是:
    // 某个相似用户越像目标用户、给某部电影分越高，
    // 这部电影累积到的推荐分数就越高。
    std::map<int, double> movieScores;

    // Week13 Performance:
    // 这里使用 const auto& 遍历 similarUsers，而不是 auto similarUser。
    // - auto similarUser 会在每次循环时复制一个 pair<int, double>。
    // - const auto& similarUser 不复制，只读引用原元素。
    //
    // 在当前小数据集里差异不大，但当用户数量/评分数量变大时，
    // “避免不必要复制”会成为重要优化点。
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

    // map 默认按 key(movieId) 排序，不会按推荐分数排序。
    // 所以要转成 vector<pair<int,double>>，再用 sort + lambda 按 second 排序。
    //
    // 设计理由:
    // - map 适合累积每部电影的分数。
    // - vector 适合排序和取前 N 个。
    // 两种容器各做自己擅长的事情。
    std::vector<std::pair<int, double>> sortedScores(movieScores.begin(), movieScores.end());
    std::sort(sortedScores.begin(), sortedScores.end(),
              [](const std::pair<int, double>& a, const std::pair<int, double>& b) {
                  return a.second > b.second;
              });

    // Week13 Performance:
    // sortedScores 可能包含很多候选电影，所以同样使用 const auto&。
    // 这符合课件原则: 类对象、pair、vector 元素读取时优先用 const reference。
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
