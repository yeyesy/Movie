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
    // RatingManager 只负责评分记录本身，以及和 Movie/User 的联动。
    std::vector<Rating> ratings;

public:
    bool loadFromFile(const std::string& filename) override;
    bool saveToFile(const std::string& filename) const override;
    std::size_t size() const override;

    bool addRating(int movieId, int userId, double score,
                   MovieManager& movieManager,
                   const UserManager& userManager);

    // 第10周:
    // 找出某个用户的全部评分记录。
    // 这是后续计算“用户相似度”的基础数据来源。
    std::vector<Rating> findByUser(int userId) const;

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
