#pragma once

// W12 重构重点: 去除 magic number
//
// magic number 是指代码里突然出现、但读者不知道含义的数字。
// 例如 -100.0、3、5、4.0 如果直接散落在推荐算法中，
// 老师看到时会追问“这些数字为什么是这个值?”。
//
// 这里把项目中有业务含义的数字集中放进 ProjectConstants namespace。
// 好处:
// 1. 名字本身解释含义，代码更容易读。
// 2. 以后要修改规则时，只改一个地方。
// 3. M3/M4 答辩时可以清楚说明这些阈值的设计理由。
namespace ProjectConstants {
// 评分合法范围: 本项目菜单中提示用户输入 1.0 ~ 5.0。
inline constexpr double MIN_RATING_SCORE = 1.0;
inline constexpr double MAX_RATING_SCORE = 5.0;

// 相似度特殊值:
// -100 表示两个用户没有共同评分电影，无法比较。
// -101 用作“找最大相似度”时的初始值，保证第一次有效结果可以覆盖它。
inline constexpr double NO_COMMON_MOVIE_SIMILARITY = -100.0;
inline constexpr double INITIAL_BEST_SIMILARITY = -101.0;

// 推荐算法默认参数:
// DEFAULT_SIMILAR_USER_COUNT: 默认参考最相似的 3 个用户。
// DEFAULT_RECOMMENDATION_COUNT: 默认推荐 5 部电影。
// DEFAULT_MIN_RECOMMEND_SCORE: 相似用户至少给 4 分，才认为这部电影值得推荐。
inline constexpr int DEFAULT_SIMILAR_USER_COUNT = 3;
inline constexpr int DEFAULT_RECOMMENDATION_COUNT = 5;
inline constexpr double DEFAULT_MIN_RECOMMEND_SCORE = 4.0;
}
