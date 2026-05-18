#include "RatingManager.h"

#include <sstream>

bool RatingManager::loadFromFile(const std::string& filename) {
    std::ifstream file;
    if (!openInputFile(file, filename)) {
        return false;
    }

    ratings.clear();

    std::string line;
    std::getline(file, line);  // CSV header skip

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string token;
        int movieId = 0;
        int userId = 0;
        double score = 0.0;

        std::getline(ss, token, ',');
        movieId = std::stoi(token);
        std::getline(ss, token, ',');
        userId = std::stoi(token);
        std::getline(ss, token, ',');
        score = std::stod(token);

        ratings.emplace_back(movieId, userId, score);
    }

    file.close();
    return true;
}

bool RatingManager::saveToFile(const std::string& filename) const {
    std::ofstream file;
    if (!openOutputFile(file, filename)) {
        return false;
    }

    file << "movieId,userId,score\n";
    for (const auto& rating : ratings) {
        file << rating.getMId() << ","
             << rating.getUId() << ","
             << rating.getScore() << "\n";
    }

    file.close();
    return true;
}

bool RatingManager::addRating(int movieId, int userId, double score,
                              MovieManager& movieManager,
                              const UserManager& userManager) {
    Movie* movie = movieManager.findMovieById(movieId);
    const User* user = userManager.findUserById(userId);

    if (movie == nullptr || user == nullptr) {
        return false;
    }

    if (score < 1.0 || score > 5.0) {
        return false;
    }

    ratings.emplace_back(movieId, userId, score);
    movie->addRating(score);
    return true;
}

void RatingManager::showAllRatings() const {
    std::cout << "\n--- Rating List ---" << std::endl;
    if (ratings.empty()) {
        std::cout << "No ratings found." << std::endl;
        return;
    }

    for (const auto& rating : ratings) {
        rating.display();
    }
}

void RatingManager::showRatingsForMovie(int movieId, const MovieManager& movieManager) const {
    const Movie* movie = movieManager.findMovieById(movieId);
    if (movie == nullptr) {
        std::cout << "Movie not found." << std::endl;
        return;
    }

    std::cout << "\n--- Ratings For " << movie->getTitle() << " ---" << std::endl;

    bool found = false;
    for (const auto& rating : ratings) {
        if (rating.getMId() == movieId) {
            rating.display();
            found = true;
        }
    }

    if (!found) {
        std::cout << "No ratings found for this movie." << std::endl;
    }
}
