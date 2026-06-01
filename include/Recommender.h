#pragma once

#include <vector>

#include "Movie.h"
#include "MovieManager.h"
#include "ProjectConstants.h"
#include "RatingManager.h"

// M2 -> M3 新增设计: Recommender 推荐器
//
// M2 主要是“保存和管理电影/用户/评分”。
// M3 在此基础上新增“根据评分数据产生推荐结果”的功能。
//
// 为什么单独做 Recommender 类?
// - MovieManager 只应该负责电影数据管理。
// - RatingManager 只应该负责评分数据管理。
// - 推荐算法需要同时使用电影和评分，如果放进某一个 Manager，会让职责混乱。
// - 单独做 Recommender 可以让“推荐逻辑”集中在一个地方，之后也方便改算法。
class Recommender {
private:
    // M2 -> M3 新增语法点: 引用成员 reference member
    //
    // MovieManager& 和 RatingManager& 表示 Recommender 不复制数据，
    // 而是直接使用系统里已经存在的 Manager。
    //
    // 为什么不用普通对象成员?
    // - 如果写成 MovieManager movieManager，会复制一份电影数据。
    // - 推荐器看到的可能不是主程序里的最新数据。
    //
    // 为什么用引用?
    // - 避免复制大量 vector 数据。
    // - 保证推荐器和主菜单使用的是同一份电影/评分数据。
    // - 这体现了 M3 中“多个类协作完成推荐”的设计。
    MovieManager& movieManager;
    RatingManager& ratingManager;

public:
    // M2 -> M3 新增语法点: constructor initializer list
    //
    // 引用成员必须在构造函数初始化列表中初始化，不能先空着再赋值。
    // 所以 Recommender.cpp 中会写:
    //   : movieManager(movieManager), ratingManager(ratingManager)
    //
    // 设计理由:
    // - Recommender 一创建，就必须绑定到真实的 MovieManager 和 RatingManager。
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
    // M2 -> M3 新增语法点: vector<pair<int, double>>
    //
    // pair<int, double> 同时保存两个值:
    // - first  = userId
    // - second = similarity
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
                                 int k = ProjectConstants::DEFAULT_SIMILAR_USER_COUNT,
                                 int n = ProjectConstants::DEFAULT_RECOMMENDATION_COUNT,
                                 double minScore = ProjectConstants::DEFAULT_MIN_RECOMMEND_SCORE) const;
};
