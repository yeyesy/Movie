#pragma once

#include <vector>

#include "Rating.h"

struct SimilarityResult {
    // 第10周:
    // 这不是单纯“为了多存几个值”，而是为了把相似度计算过程显式保留下来。
    // 这样有两个好处:
    // 1. 写推荐逻辑时可以直接复用这些中间结果
    // 2. 调试时可以直接看到 commonCount / scoreDiffSum 是否合理
    //
    // 共同评分过的电影数量
    int commonCount;
    // 这些共同电影的评分差绝对值总和
    double scoreDiffSum;
    // 最终相似度分数
    double similarity;
};

class SimilarityCalculator {
public:
    // 第10周: 这是“用户相似度计算器”的核心接口。
    // 输入:
    // - user1: 第一个用户的评分记录 목록
    // - user2: 第二个用户的评分记录 목록
    // 输出:
    // - 相似度分数，值越大表示口味越相似
    //
    // 为什么返回 double?
    // - 因为当前项目里的评分是 double 类型
    // - 评分差之和也可能带有小数，所以直接返回 double 更自然
    //
    // 为什么用 const vector<Rating>& ?
    // - 不复制整份评分数据，效率更好
    // - const 表示这个函数不会修改原始评分记录
    static double calculate(const std::vector<Rating>& user1,
                            const std::vector<Rating>& user2);

    // 第10周 2차시:
    // 除了最终分数，也把“共同电影数”和“评分差总和”一起返回。
    //
    // 为什么这个函数很重要?
    // - week10_s2 里调试的重点就是看这些中间值
    // - 如果只返回一个 similarity，出错时很难判断到底是哪一步坏了
    // - 现在可以同时观察“匹配数量”和“差值累加”是否符合预期
    static SimilarityResult calculateDetailed(const std::vector<Rating>& user1,
                                              const std::vector<Rating>& user2);
};
