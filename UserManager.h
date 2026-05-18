#pragma once

#include <string>
#include <vector>

#include "BaseManager.h"
#include "User.h"

class UserManager : public BaseManager {
private:
    std::vector<User> users;

public:
    bool loadFromFile(const std::string& filename) override;
    bool saveToFile(const std::string& filename) const override;

    bool addUser(const User& user);
    User* findUserById(int userId);
    const User* findUserById(int userId) const;
    void showAllUsers() const;
};
