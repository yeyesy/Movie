#pragma once

#include <string>
#include <vector>

#include "BaseManager.h"
#include "MovieManager.h"
#include "Rating.h"
#include "SimilarityCalculator.h"
#include "UserManager.h"

class RatingManager : public BaseManager {
private:
    // M2 -> M3 新增/强化语法点: vector<Rating>
    //
    // ratings 保存所有评分记录，每条 Rating 连接一个 userId、movieId 和 score。
    // 推荐算法需要大量遍历评分数据，所以把评分集中放在 RatingManager 管理。
    std::vector<Rating> ratings;

public:
    // M2 -> M3 新增语法点: override
    //
    // RatingManager 继承 BaseManager 后，必须实现这些函数。
    // 这样老师看到代码时，可以确定每个 Manager 都有统一的文件 I/O 接口。
    bool loadFromFile(const std::string& filename) override;
    bool saveToFile(const std::string& filename) const override;
    std::size_t size() const override;

    // M2 -> M3 新增/强化语法点: 引用参数 reference
    //
    // MovieManager& movieManager:
    // - addRating 时需要确认电影是否存在，并更新电影平均评分。
    // - 用引用可以直接操作原来的 MovieManager，而不是复制一份。
    //
    // const UserManager& userManager:
    // - 这里只需要检查用户是否存在，不需要修改用户数据。
    // - const 引用既避免复制，也保证函数内部不会改 userManager。
    //
    // 设计理由:
    // - 评分不是孤立数据，它必须和电影、用户保持一致。
    // - 引用参数让 RatingManager 可以和其他 Manager 协作。
    bool addRating(int movieId, int userId, double score,
                   MovieManager& movieManager,
                   const UserManager& userManager);

    // 第10周:
    // 找出某个用户的全部评分记录。
    // 这是后续计算“用户相似度”的基础数据来源。
    std::vector<Rating> findByUser(int userId) const;

    // W12 重构重点:
    // Manager::loadAllData() 需要用评分记录更新 Movie 的平均分。
    // 以前做法是 RatingManager 读完 ratings.csv 后，Manager 再重新打开同一个 CSV。
    // 现在直接提供只读引用，复用已经加载到内存里的 ratings，避免重复文件 I/O。
    const std::vector<Rating>& getRatings() const;

    // 收集当前评分表中出现过的所有用户 ID。
    // 用于后续遍历所有用户，逐一比较相似度。
    std::vector<int> getAllUserIds() const;

    // 给定目标用户 ID，找出与他最相似的另一个用户。
    // bestSimilarity 通过引用参数带回“最高相似度分数”。
    int findMostSimilarUser(int targetUserId, double& bestSimilarity) const;

    // 第10周 2차시:
    // 直接比较两个指定用户，并把详细结果返回给调用者。
    //
    // 这个函数的意义:
    // - 便于手动验证课件里的示例
    // - 便于菜单直接输出调试信息
    // - 便于后续 GDB 调试时把问题范围缩小到“两个指定用户”
    SimilarityResult compareUsers(int userId1, int userId2) const;
    void showAllRatings() const;
    void showRatingsForMovie(int movieId, const MovieManager& movieManager) const;
};
