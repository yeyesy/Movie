#include "Manager.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>

bool Manager::loadMovies(const std::string& filename) {
    std::ifstream fin(filename);
    if (!fin.is_open()) {
        std::cout << "Failed to open movie file: " << filename << std::endl;
        return false;
    }

    movies.clear();

    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) {
            continue;
        }

        // 文件格式: id|title|genre|year
        std::stringstream ss(line);
        std::string idText;
        std::string title;
        std::string genre;
        std::string yearText;

        if (!std::getline(ss, idText, '|') ||
            !std::getline(ss, title, '|') ||
            !std::getline(ss, genre, '|') ||
            !std::getline(ss, yearText, '|')) {
            continue;
        }

        int id = std::stoi(idText);
        int year = std::stoi(yearText);
        addMovie(Movie(id, title, genre, year));
    }

    return true;
}

bool Manager::loadUsers(const std::string& filename) {
    std::ifstream fin(filename);
    if (!fin.is_open()) {
        std::cout << "Failed to open user file: " << filename << std::endl;
        return false;
    }

    users.clear();

    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) {
            continue;
        }

        // 文件格式: id|name|email
        std::stringstream ss(line);
        std::string idText;
        std::string name;
        std::string email;

        if (!std::getline(ss, idText, '|') ||
            !std::getline(ss, name, '|') ||
            !std::getline(ss, email, '|')) {
            continue;
        }

        int id = std::stoi(idText);
        addUser(User(id, name, email));
    }

    return true;
}

bool Manager::loadRatings(const std::string& filename) {
    std::ifstream fin(filename);
    if (!fin.is_open()) {
        std::cout << "Failed to open rating file: " << filename << std::endl;
        return false;
    }

    ratings.clear();

    for (auto& movie : movies) {
        // 重新读取评分前，先把电影的评分统计清空，再重新累计。
        movie = Movie(movie.getId(), movie.getTitle(), movie.getGenre(), movie.getReleaseYear());
    }

    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) {
            continue;
        }

        // 文件格式: movieId|userId|score
        std::stringstream ss(line);
        std::string movieIdText;
        std::string userIdText;
        std::string scoreText;

        if (!std::getline(ss, movieIdText, '|') ||
            !std::getline(ss, userIdText, '|') ||
            !std::getline(ss, scoreText, '|')) {
            continue;
        }

        int movieId = std::stoi(movieIdText);
        int userId = std::stoi(userIdText);
        double score = std::stod(scoreText);
        addRating(movieId, userId, score);
    }

    return true;
}

bool Manager::loadAllData(const std::string& movieFile,
                          const std::string& userFile,
                          const std::string& ratingFile) {
    bool movieLoaded = loadMovies(movieFile);
    bool userLoaded = loadUsers(userFile);
    bool ratingLoaded = loadRatings(ratingFile);

    if (movieLoaded && userLoaded && ratingLoaded) {
        std::cout << "Data loaded successfully." << std::endl;
        return true;
    }

    std::cout << "Data loading failed." << std::endl;
    return false;
}

bool Manager::addMovie(const Movie& movie) {
    // 电影 ID 作为唯一标识，避免重复添加。
    if (findMovieById(movie.getId()) != nullptr) {
        return false;
    }
    movies.push_back(movie);
    return true;
}

bool Manager::addUser(const User& user) {
    // 用户 ID 作为唯一标识，避免重复添加。
    if (findUserById(user.getUId()) != nullptr) {
        return false;
    }
    users.push_back(user);
    return true;
}

bool Manager::addRating(int movieId, int userId, double score) {
    Movie* movie = findMovieById(movieId);
    User* user = findUserById(userId);

    if (movie == nullptr || user == nullptr) {
        return false;
    }

    if (score < 1.0 || score > 5.0) {
        return false;
    }

    // Rating 记录和 Movie 的平均分统计要一起更新。
    ratings.emplace_back(movieId, userId, score);
    movie->addRating(score);
    return true;
}

Movie* Manager::findMovieById(int movieId) {
    for (auto& movie : movies) {
        if (movie.getId() == movieId) {
            return &movie;
        }
    }
    return nullptr;
}

Movie* Manager::findMovieByTitle(const std::string& title) {
    for (auto& movie : movies) {
        if (movie.getTitle() == title) {
            return &movie;
        }
    }
    return nullptr;
}

User* Manager::findUserById(int userId) {
    for (auto& user : users) {
        if (user.getUId() == userId) {
            return &user;
        }
    }
    return nullptr;
}

void Manager::showAllMovies() const {
    std::cout << "\n--- Movie List ---" << std::endl;
    if (movies.empty()) {
        std::cout << "No movies found." << std::endl;
        return;
    }

    for (const auto& movie : movies) {
        movie.display();
    }
}

void Manager::showMenu() const {
    std::cout << "\n=== Movie Recommender ===" << std::endl;
    std::cout << "[ Movie ]" << std::endl;
    std::cout << "1. Add movie" << std::endl;
    std::cout << "2. Search by title" << std::endl;
    std::cout << "3. Show all movies" << std::endl;
    std::cout << "4. Show movies sorted by rating" << std::endl;
    std::cout << "[ User ]" << std::endl;
    std::cout << "5. Add user" << std::endl;
    std::cout << "6. Show all users" << std::endl;
    std::cout << "[ Rating ]" << std::endl;
    std::cout << "7. Add rating" << std::endl;
    std::cout << "8. Show ratings for a movie" << std::endl;
    std::cout << "9. Reload data files" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "Select > ";
}

void Manager::showAllUsers() const {
    std::cout << "\n--- User List ---" << std::endl;
    if (users.empty()) {
        std::cout << "No users found." << std::endl;
        return;
    }

    for (const auto& user : users) {
        user.display();
    }
}

void Manager::showAllRatings() const {
    std::cout << "\n--- Rating List ---" << std::endl;
    if (ratings.empty()) {
        std::cout << "No ratings found." << std::endl;
        return;
    }

    for (const auto& rating : ratings) {
        rating.display();
    }
}

void Manager::showMoviesSortedByRating() const {
    std::cout << "\n--- Movies Sorted By Rating ---" << std::endl;
    if (movies.empty()) {
        std::cout << "No movies found." << std::endl;
        return;
    }

    std::vector<Movie> sortedMovies = movies;
    // 这里直接复用 Movie::operator< 的比较规则。
    std::sort(sortedMovies.begin(), sortedMovies.end());

    for (auto it = sortedMovies.rbegin(); it != sortedMovies.rend(); ++it) {
        std::cout << *it << std::endl;
    }
}

void Manager::showRatingsForMovie(int movieId) const {
    const Movie* movie = nullptr;
    for (const auto& currentMovie : movies) {
        if (currentMovie.getId() == movieId) {
            movie = &currentMovie;
            break;
        }
    }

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

void Manager::run() {
    loadAllData("movies.txt", "users.txt", "ratings.txt");

    int choice = 0;
    while (true) {
        showMenu();

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter a valid number." << std::endl;
            continue;
        }

        if (choice == 0) {
            std::cout << "Goodbye!" << std::endl;
            break;
        }

        if (choice == 1) {
            // 交互式输入一部新电影并加入 movies 벡터。
            int movieId = 0;
            int releaseYear = 0;
            std::string title;
            std::string genre;

            std::cout << "Movie ID: ";
            std::cin >> movieId;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Title: ";
            std::getline(std::cin, title);
            std::cout << "Genre: ";
            std::getline(std::cin, genre);
            std::cout << "Release year: ";
            std::cin >> releaseYear;

            if (addMovie(Movie(movieId, title, genre, releaseYear))) {
                std::cout << "Movie added successfully." << std::endl;
            } else {
                std::cout << "Failed to add movie. Check duplicate movie ID." << std::endl;
            }
        } else if (choice == 2) {
            // 标题搜索支持带空格的输入，所以使用 getline。
            std::string title;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Movie title: ";
            std::getline(std::cin, title);

            Movie* movie = findMovieByTitle(title);
            if (movie == nullptr) {
                std::cout << "Movie not found." << std::endl;
            } else {
                std::cout << *movie << std::endl;
            }
        } else if (choice == 3) {
            showAllMovies();
        } else if (choice == 4) {
            showMoviesSortedByRating();
        } else if (choice == 5) {
            // 添加用户后，后续才能给该用户录入评分。
            int userId = 0;
            std::string name;
            std::string email;

            std::cout << "User ID: ";
            std::cin >> userId;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Name: ";
            std::getline(std::cin, name);
            std::cout << "Email: ";
            std::getline(std::cin, email);

            if (addUser(User(userId, name, email))) {
                std::cout << "User added successfully." << std::endl;
            } else {
                std::cout << "Failed to add user. Check duplicate user ID." << std::endl;
            }
        } else if (choice == 6) {
            showAllUsers();
        } else if (choice == 7) {
            // 评分功能依赖“电影存在 + 用户存在 + 分数合法”三项条件。
            int movieId = 0;
            int userId = 0;
            double score = 0.0;

            std::cout << "Movie ID: ";
            std::cin >> movieId;
            std::cout << "User ID: ";
            std::cin >> userId;
            std::cout << "Score (1.0 ~ 5.0): ";
            std::cin >> score;

            if (addRating(movieId, userId, score)) {
                std::cout << "Rating added successfully." << std::endl;
            } else {
                std::cout << "Failed to add rating. Check movie ID, user ID, or score." << std::endl;
            }
        } else if (choice == 8) {
            int movieId = 0;
            std::cout << "Movie ID: ";
            std::cin >> movieId;
            showRatingsForMovie(movieId);
        } else if (choice == 9) {
            loadAllData("movies.txt", "users.txt", "ratings.txt");
        } else {
            std::cout << "Invalid menu number." << std::endl;
        }
    }
}
