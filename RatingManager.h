#pragma once

#include <string>
#include <vector>

#include "BaseManager.h"
#include "MovieManager.h"
#include "Rating.h"
#include "UserManager.h"

class RatingManager : public BaseManager {
private:
    // RatingManager 只负责评分记录本身，以及和 Movie/User 的联动。
    std::vector<Rating> ratings;

public:
    bool loadFromFile(const std::string& filename) override;
    bool saveToFile(const std::string& filename) const override;

    bool addRating(int movieId, int userId, double score,
                   MovieManager& movieManager,
                   const UserManager& userManager);
    void showAllRatings() const;
    void showRatingsForMovie(int movieId, const MovieManager& movieManager) const;
};
