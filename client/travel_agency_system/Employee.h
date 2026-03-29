#pragma once
#include <string>

class Employee {
public:
    int id;
    std::string username;
    std::string passwordHash;
    std::string name;

    Employee(int id, std::string username, std::string passwordHash, std::string name)
        : id(id), username(username), passwordHash(passwordHash), name(name) {}
};