#pragma once

#include <string>

#include "MovieManager.h"
#include "RatingManager.h"
#include "UserManager.h"

class Manager {
private:
    // 总控 Manager 只负责协调，不直接保存底层 vector。
    MovieManager movieManager;
    UserManager userManager;
    RatingManager ratingManager;

    bool loadAllData();
    bool saveAllData() const;

public:
    void showMenu() const;
    void run();
};
