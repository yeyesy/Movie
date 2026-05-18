#include "User.h"
#include <iostream>

// 第3周: 初始化列表可以直接初始化 private 成员。
User::User() : u_id(0), u_name(""), u_email("") {}

User::User(int id, const std::string& name, const std::string& email)
    : u_id(id), u_name(name), u_email(email) {}

int         User::getUId()    const { return u_id; }
std::string User::getUName()  const { return u_name; }
std::string User::getUEmail() const { return u_email; }

void User::display() const {
    std::cout << "User ID: " << u_id << " | Name: " << u_name << " | Email: " << u_email << std::endl;
}
