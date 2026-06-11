#pragma once

#include <string>

#include "MovieManager.h"
#include "RatingManager.h"
#include "Recommender.h"
#include "UserManager.h"

class Manager {
private:
    // 总控 Manager 只负责协调，不直接保存底层 vector。
    MovieManager movieManager;
    UserManager userManager;
    RatingManager ratingManager;
    Recommender recommender;

    bool loadAllData();
    bool saveAllData() const;
    bool handleMenuChoice(int choice);

    void handleAddMovie();
    void handleSearchMovieByTitle();
    void handleFilterMoviesByGenre() const;
    void handleAddUser();
    void handleAddRating();
    void handleShowRatingsForMovie() const;
    void handleFindMostSimilarUser() const;
    void handleCompareUsers() const;
    void handleRecommendMovies() const;

public:
    Manager();
    void showMenu() const;
    void run();
};
