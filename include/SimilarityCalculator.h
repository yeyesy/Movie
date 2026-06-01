#pragma once

#include <vector>

#include "Rating.h"

// M2 -> M3 新增语法点: struct
//
// struct SimilarityResult 用来一次返回多个相关结果。
// 如果 calculateDetailed() 只返回 double，调用者只能知道最终相似度，
// 但不知道共同电影数 commonCount 和评分差 scoreDiffSum。
//
// 为什么这样设计?
// - M3/第10周调试时，经常需要解释“相似度是怎么算出来的”。
// - 把中间结果也保存下来，答辩和调试都更清楚。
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
    // M2 -> M3 新增语法点: static member function
    //
    // static 表示调用这个函数时不需要创建 SimilarityCalculator 对象。
    // 使用方式:
    //   SimilarityCalculator::calculate(ratingsA, ratingsB);
    //
    // 为什么这样设计?
    // - 相似度计算不需要保存对象状态，只需要输入两组评分并返回结果。
    // - 所以把它设计成工具类函数，比每次 new 一个对象更简单。
    //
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
