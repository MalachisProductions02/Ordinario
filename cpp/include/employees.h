#ifndef EMPLOYEES_H
#define EMPLOYEES_H

#include <string>

struct Employee {
    int id;
    std::string nombre;
    std::string password;
    std::string rol;
};

bool authenticateEmployee(const std::string& filePath, int id, const std::string& password, Employee& employee);

bool addEmployee(const std::string& filePath, const Employee& employee);

bool removeEmployee(const std::string& filePath, int id);

bool updateEmployee(const std::string& filePath, int id, const Employee& updatedEmployee);

#endif
