#pragma once

#include <string>
#include <vector>

#include "BaseManager.h"
#include "User.h"

class UserManager : public BaseManager {
private:
    // 用户相关的增删查与文件 저장 都集中在这里。
    std::vector<User> users;

public:
    bool loadFromFile(const std::string& filename) override;
    bool saveToFile(const std::string& filename) const override;
    std::size_t size() const override;

    bool addUser(const User& user);
    User* findUserById(int userId);
    const User* findUserById(int userId) const;
    void showAllUsers() const;
};
