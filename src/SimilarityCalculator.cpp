#include "SimilarityCalculator.h"

#include <cmath>

#include "ProjectConstants.h"

double SimilarityCalculator::calculate(const std::vector<Rating>& user1,
                                       const std::vector<Rating>& user2) {
    // 这个轻量接口适合“我只想要最终分数”的场景。
    // 真正的计算逻辑统一走 detailed 版本，避免重复代码。
    SimilarityResult result = calculateDetailed(user1, user2);
    return result.similarity;
}

SimilarityResult SimilarityCalculator::calculateDetailed(const std::vector<Rating>& user1,
                                                         const std::vector<Rating>& user2) {
    // M2 -> M3 新增语法点: const std::vector<Rating>&
    //
    // user1 和 user2 是两个用户的评分列表。
    // 用 const 引用传参有两个目的:
    // 1. & 避免复制整份 vector，提高效率。
    // 2. const 保证相似度计算不会修改原始评分。
    //
    // 为什么这样设计?
    // - 推荐算法会频繁比较用户，如果每次都复制 vector，会浪费时间和内存。
    // - 相似度计算只应该“读取评分”，不应该改变评分数据。
    // commonCount:
    // 两个用户共同评分过的电影数量
    int commonCount = 0;

    // scoreDiffSum:
    // 共同评分电影的“评分差绝对值”总和
    double scoreDiffSum = 0.0;

    // 第10周/M3 新增算法实现:
    // 用双重循环找出两个用户共同评分过的电影。
    //
    // 外层: 遍历 user1 的每条评分
    // 内层: 遍历 user2 的每条评分
    // 如果 movieId 一样，说明两个人都评价过同一部电影
    for (const Rating& r1 : user1) {
        for (const Rating& r2 : user2) {
            if (r1.getMId() == r2.getMId()) {
                // 一旦 movieId 相同，说明发现了一部“共同评分电影”。
                commonCount++;

                // abs(评分1 - 评分2):
                // 只关心“差多少”，不关心谁高谁低
                scoreDiffSum += std::abs(r1.getScore() - r2.getScore());
            }
        }
    }

    // M3 推荐算法 edge case:
    // 如果没有共同评分电影:
    // 说明两个人几乎没有可比较的依据
    // 课件里建议返回一个很低的分数，表示“无法比较”
    if (commonCount == 0) {
        // 这里把 0, 0.0, -100.0 一起返回，
        // 调试时一眼就能知道: 不是差值问题，而是“根本没有共同电影”。
        return {0, 0.0, ProjectConstants::NO_COMMON_MOVIE_SIMILARITY};
    }

    // 第10周简化公式:
    // similarity = (共同电影数 * 10) - 评分差之和
    //
    // 含义:
    // - 共同电影越多，分数越高
    // - 评分差越大，分数越低
    //
    // 注意:
    // 这里故意把最终值也放进 SimilarityResult，
    // 这样调用方既能看中间过程，也不用自己重复算一遍公式。
    return {commonCount, scoreDiffSum, (commonCount * 10.0) - scoreDiffSum};
}
