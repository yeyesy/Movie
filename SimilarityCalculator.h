#pragma once

#include <vector>

#include "Rating.h"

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
};
