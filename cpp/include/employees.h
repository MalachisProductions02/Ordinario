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

#endif
