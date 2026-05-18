#pragma once

#include <vector>

#include "Movie.h"
#include "MovieManager.h"
#include "RatingManager.h"

class Recommender {
private:
    // 第11周:
    // 推荐器本身不拥有电影/评分数据，只是“借用”现有 Manager 的数据。
    // 用引用可以避免复制大量对象，也能保持数据和主系统同步。
    MovieManager& movieManager;
    RatingManager& ratingManager;

public:
    // 第11周:
    // 引用成员必须在初始化列表里初始化，所以构造函数是必须的。
    Recommender(MovieManager& movieManager, RatingManager& ratingManager);

    // 计算两个指定用户之间的相似度。
    //
    // 为什么单独保留这个接口?
    // - 有时候只想知道“两个人像不像”，并不马上做推荐
    // - 可以给菜单、测试代码、调试代码直接复用
    // - 内部继续统一复用 SimilarityCalculator，避免算法逻辑分散
    double calculateSimilarity(int userId1, int userId2) const;

    // 找出与目标用户最相似的前 K 个用户。
    //
    // 返回值:
    // - pair.first  = userId
    // - pair.second = similarity
    //
    // 为什么返回 vector<pair<int, double>> ?
    // - 第11周课件明确推荐这种结构
    // - 后面排序、截取前 K 个、打印结果都很方便
    std::vector<std::pair<int, double>> findSimilarUsers(int targetUserId, int k) const;

    // 给目标用户推荐前 N 部电影。
    //
    // 参数:
    // - targetUserId: 要给谁推荐
    // - k: 参考多少个相似用户
    // - n: 最终返回多少部电影
    // - minScore: 相似用户至少打到多少分，才把这部电影纳入候选
    //
    // 为什么 recommend() 返回 vector<Movie> ?
    // - 最终给菜单和用户展示时，最直接的就是电影对象本身
    // - 这样外层不需要再额外根据 movieId 查一次电影信息
    std::vector<Movie> recommend(int targetUserId,
                                 int k = 3,
                                 int n = 5,
                                 double minScore = 4.0) const;
};
