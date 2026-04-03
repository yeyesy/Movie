#pragma once
#include <string>

class User {
private:
    int         u_id;      
    std::string u_name;    
    std::string u_email;   

public:
    User(); 
    User(int id, const std::string& name, const std::string& email);

    int         getUId()    const; 
    std::string getUName()  const;
    std::string getUEmail() const;

    void display() const; 
};
