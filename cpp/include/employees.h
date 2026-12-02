#ifndef EMPLOYEES_H
#define EMPLOYEES_H

#include <string>

struct Employee {
    int id;
    std::string nombre;
    std::string password;
    std::string rol;
};

// Verifica el ID
bool authenticateEmployee(const std::string& filePath, int id, const std::string& password, Employee& employee);

// Agrega un empleado
bool addEmployee(const std::string& filePath, const Employee& employee);

// Quita un empleado
bool removeEmployee(const std::string& filePath, int id);

// Actualiza la info del empleado
bool updateEmployee(const std::string& filePath, int id, const Employee& updatedEmployee);

#endif
