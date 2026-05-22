#pragma once
#include <string>

class User {
private:
    int         u_id;      
    std::string u_name;    
    std::string u_email;   

public:
    // 第3周: User 类和 Movie 类一样，用构造函数初始化对象。
    User(); 
    User(int id, const std::string& name, const std::string& email);

    // 第5周: getter 只读，因此加 const。
    int         getUId()    const; 
    std::string getUName()  const;
    std::string getUEmail() const;

    void display() const; 
};
