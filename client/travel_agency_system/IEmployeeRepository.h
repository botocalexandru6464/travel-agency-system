#pragma once
#include <string>
#include "Employee.h"

class IEmployeeRepository {
public:
    virtual ~IEmployeeRepository() = default;
    virtual Employee* findByUsername(const std::string& username) = 0;
    virtual Employee* authenticate(const std::string& username, const std::string& password) = 0;
};