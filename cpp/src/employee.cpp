#include "employees.h"
#include <nlohmann/json.hpp>
#include <fstream>

using json = nlohmann::json;

bool authenticateEmployee(const std::string& filePath, int id, const std::string& password,
    Employee& employee) {
        std::ifstream input (filePath);

        if (!input.is_open()) {
            return false;
        }

        json data;

        try {
            input >> data;
        }
        catch (...) {
            return false;
        }

        input.close();

        for (const auto& item : data["empleados"]) {
            if (item["id"].get<int>() == id && item["password"].get<std::string>() == password) {
                employee.id = item["id"];
                employee.nombre = item["nombre"];
                employee.password = item["password"];
                employee.rol = item["rol"];

                return true;
            }
        }

        return false;
    }
    