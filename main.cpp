#include <iostream>
#include <vector>
#include "Movie.h"
#include "User.h"
#include "Rating.h"

int main() {
    std::vector<Movie> movies;
    movies.emplace_back(1, "Parasite", "Thriller", 2019);
    movies.emplace_back(2, "Inception", "Sci-Fi", 2010);

    std::vector<User> users;
    users.emplace_back(101, "Alice", "alice@ssu.ac.kr");
    users.emplace_back(102, "Bob", "bob@ssu.ac.kr");

    std::vector<Rating> ratings;
    ratings.emplace_back(1, 101, 4.5);
    ratings.emplace_back(1, 102, 6.0); // 测试无效评分

    std::cout << "--- Movie Data ---" << std::endl;
    for (const auto& m : movies) m.display();

    std::cout << "\n--- User Data ---" << std::endl;
    for (const auto& u : users) u.display();

    std::cout << "\n--- Rating Records ---" << std::endl;
    for (const auto& r : ratings) r.display();

    return 0;
}
