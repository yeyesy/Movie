#include "UserManager.h"

#include <iostream>
#include <stdexcept>
#include <sstream>

bool UserManager::loadFromFile(const std::string& filename) {
    std::ifstream file;
    if (!openInputFile(file, filename)) {
        return false;
    }

    users.clear();

    std::string line;
    int lineNumber = 1;
    std::getline(file, line);  // CSV header skip

    while (std::getline(file, line)) {
        lineNumber++;
        if (line.empty()) {
            continue;
        }

        try {
            // CSV 格式: id,name,email
            std::stringstream ss(line);
            std::string token;
            std::string name;
            std::string email;

            if (!std::getline(ss, token, ',')) {
                throw std::invalid_argument("missing user id");
            }
            int id = std::stoi(token);
            if (!std::getline(ss, name, ',')) {
                throw std::invalid_argument("missing user name");
            }
            if (!std::getline(ss, email, ',')) {
                throw std::invalid_argument("missing user email");
            }

            addUser(User(id, name, email));
        } catch (const std::exception& e) {
            // W12 异常处理:
            // 用户 CSV 某一行损坏时，只跳过该行，避免整个程序无法启动。
            std::cerr << "Skipping invalid user CSV line "
                      << lineNumber << ": " << e.what() << std::endl;
        }
    }

    file.close();
    return true;
}

bool UserManager::saveToFile(const std::string& filename) const {
    std::ofstream file;
    if (!openOutputFile(file, filename)) {
        return false;
    }

    file << "id,name,email\n";
    for (const auto& user : users) {
        file << user.getUId() << ","
             << user.getUName() << ","
             << user.getUEmail() << "\n";
    }

    file.close();
    return true;
}

std::size_t UserManager::size() const {
    return users.size();
}

bool UserManager::addUser(const User& user) {
    if (findUserById(user.getUId()) != nullptr) {
        return false;
    }
    // 第4周: 用户对象同样放进 vector，方便动态扩展。
    users.push_back(user);
    return true;
}

User* UserManager::findUserById(int userId) {
    for (auto& user : users) {
        if (user.getUId() == userId) {
            return &user;
        }
    }
    return nullptr;
}

const User* UserManager::findUserById(int userId) const {
    for (const auto& user : users) {
        if (user.getUId() == userId) {
            return &user;
        }
    }
    return nullptr;
}

void UserManager::showAllUsers() const {
    std::cout << "\n--- User List ---" << std::endl;
    if (users.empty()) {
        std::cout << "No users found." << std::endl;
        return;
    }

    for (const auto& user : users) {
        user.display();
    }
}
