#include "SimilarityCalculator.h"

#include <cmath>

double SimilarityCalculator::calculate(const std::vector<Rating>& user1,
                                       const std::vector<Rating>& user2) {
    // commonCount:
    // 两个用户共同评分过的电影数量
    int commonCount = 0;

    // scoreDiffSum:
    // 共同评分电影的“评分差绝对值”总和
    double scoreDiffSum = 0.0;

    // 第10周:
    // 用双重循环找出两个用户共同评分过的电影。
    //
    // 外层: 遍历 user1 的每条评分
    // 内层: 遍历 user2 的每条评分
    // 如果 movieId 一样，说明两个人都评价过同一部电影
    for (const Rating& r1 : user1) {
        for (const Rating& r2 : user2) {
            if (r1.getMId() == r2.getMId()) {
                commonCount++;

                // abs(评分1 - 评分2):
                // 只关心“差多少”，不关心谁高谁低
                scoreDiffSum += std::abs(r1.getScore() - r2.getScore());
            }
        }
    }

    // 如果没有共同评分电影:
    // 说明两个人几乎没有可比较的依据
    // 课件里建议返回一个很低的分数，表示“无法比较”
    if (commonCount == 0) {
        return -100.0;
    }

    // 第10周简化公式:
    // similarity = (共同电影数 * 10) - 评分差之和
    //
    // 含义:
    // - 共同电影越多，分数越高
    // - 评分差越大，分数越低
    return (commonCount * 10.0) - scoreDiffSum;
}
