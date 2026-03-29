#pragma once
#include "IEmployeeRepository.h"

class EmployeeService {
private:
    IEmployeeRepository& employeeRepo;

public:
    EmployeeService(IEmployeeRepository& employeeRepo) : employeeRepo(employeeRepo) {}

    Employee* login(const std::string& username, const std::string& password) {
        return employeeRepo.authenticate(username, password);
    }
};