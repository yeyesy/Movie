#pragma once

#include <string>
#include <vector>

#include "Movie.h"
#include "Rating.h"
#include "User.h"

class Manager {
private:
    // Manager 统一管理程序运行时需要的全部核心数据。
    std::vector<Movie> movies;
    std::vector<User> users;
    std::vector<Rating> ratings;

public:
    bool loadMovies(const std::string& filename);
    bool loadUsers(const std::string& filename);
    bool loadRatings(const std::string& filename);
    bool loadAllData(const std::string& movieFile,
                     const std::string& userFile,
                     const std::string& ratingFile);

    bool addMovie(const Movie& movie);
    bool addUser(const User& user);
    bool addRating(int movieId, int userId, double score);

    Movie* findMovieById(int movieId);
    Movie* findMovieByTitle(const std::string& title);
    User* findUserById(int userId);

    void showMenu() const;
    void showAllMovies() const;
    void showAllUsers() const;
    void showAllRatings() const;
    void showMoviesSortedByRating() const;
    void showRatingsForMovie(int movieId) const;
    void run();
};
