#pragma once

#include <string>
#include <vector>

#include "BaseManager.h"
#include "Movie.h"

class MovieManager : public BaseManager {
private:
    // 第7周: 电影数据只由 MovieManager 自己负责管理。
    std::vector<Movie> movies;

public:
    bool loadFromFile(const std::string& filename) override;
    bool saveToFile(const std::string& filename) const override;
    std::size_t size() const override;

    bool addMovie(const Movie& movie);
    Movie* findMovieById(int movieId);
    Movie* findMovieByTitle(const std::string& title);
    const Movie* findMovieById(int movieId) const;

    void showAllMovies() const;
    void showMoviesSortedByRating() const;
    void resetRatings();
    std::vector<Movie>& getMovies();
    const std::vector<Movie>& getMovies() const;
};
