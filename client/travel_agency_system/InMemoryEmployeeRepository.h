#pragma once
#include "IEmployeeRepository.h"
#include <vector>

class InMemoryEmployeeRepository : public IEmployeeRepository {
private:
    std::vector<Employee> employees;

public:
    InMemoryEmployeeRepository() {
        employees.push_back(Employee(1, "alex64", "password123", "Alex"));
        employees.push_back(Employee(2, "john99", "pass456", "John"));
    }

    Employee* findByUsername(const std::string& username) override {
        for (auto& e : employees)
            if (e.username == username)
                return &e;
        return nullptr;
    }

    Employee* authenticate(const std::string& username, const std::string& password) override {
        Employee* e = findByUsername(username);
        if (e && e->passwordHash == password)
            return e;
        return nullptr;
    }
};