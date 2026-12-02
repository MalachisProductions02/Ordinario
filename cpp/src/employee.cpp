#include "employees.h"
#include <nlohmann/json.hpp>
#include <fstream>

using json = nlohmann::json;

bool authenticateEmployee(const std::string &filePath, int id, const std::string &password, Employee &employee)
{
    std::ifstream input(filePath);

    // Intenta abrir el json en modo lectura
    if (!input.is_open())
    {
        return false;
    }

    json data;

    try
    {
        input >> data;
    }
    catch (...)
    {
        return false;
    }

    input.close();

    
    for (const auto &item : data["empleados"])
    {
        // Lee los items y los convierte a C++ usables
        if (item["id"].get<int>() == id && item["password"].get<std::string>() == password)
        {
            employee.id = item["id"];
            employee.nombre = item["nombre"];
            employee.password = item["password"];
            employee.rol = item["rol"];

            return true;
        }
    }

    return false;
}


bool addEmployee(const std::string &filePath, const Employee &employee)
{
    // Si no es tabajador ahí, se cierra
    if (employee.rol != "gerente" && employee.rol != "cajero")
    {
        return false;
    }

    std::ifstream input(filePath);

    // Si no se puede leer, se cierra
    if (!input.is_open())
    {
        return false;
    }

    json data;

    // Si hay error, se cierra
    try
    {
        input >> data;
    }
    catch (...)
    {
        return false;
    }

    input.close();

    // Si ya existe un empleado con el ID, se cierra
    for (const auto &item : data["empleados"])
    {
        if (item["id"].get<int>() == employee.id)
        {
            return false;
        }
    }

    // Crea un json con los nuevos datos
    json nuevoEmpleado = {
        {"id", employee.id},
        {"nombre", employee.nombre},
        {"password", employee.password},
        {"rol", employee.rol}};

    data["empleados"].push_back(nuevoEmpleado);

    // Escribe los nuevos datos en el json
    std::ofstream output(filePath);

    if (!output.is_open())
    {
        return false;
    }

    output << data.dump(4);

    return output.good();
}

// Quita al empleado
bool removeEmployee(const std::string &filePath, int id)
{
    std::ifstream input(filePath);

    if (!input.is_open())
    {
        return false;
    }

    json data;

    try
    {
        input >> data;
    }
    catch (...)
    {
        return false;
    }

    input.close();

    auto &empleados = data["empleados"];

    // Elimina el bloque del json del id del empleado
    for (auto it = empleados.begin(); it != empleados.end(); ++it)
    {
        if ((*it)["id"].get<int>() == id)
        {
            empleados.erase(it);

            std::ofstream output(filePath);

            if (!output.is_open())
            {
                return false;
            }

            output << data.dump(4);

            return output.good();
        }
    }

    return false;
}

// Actualiza el empleado
bool updateEmployee(const std::string &filePath, int id, const Employee &updatedEmployee)
{
    if (updatedEmployee.rol != "gerente" && updatedEmployee.rol != "cajero")
    {
        return false;
    }

    std::ifstream input(filePath);

    if (!input.is_open())
    {
        return false;
    }

    json data;

    try
    {
        input >> data;
    }
    catch (...)
    {
        return false;
    }

    input.close();

    auto &empleados = data["empleados"];

    for (auto &item : empleados)
    {
        // Reescribe la info
        if (item["id"].get<int>() == id)
        {
            item["nombre"] = updatedEmployee.nombre;
            item["password"] = updatedEmployee.password;
            item["rol"] = updatedEmployee.rol;

            std::ofstream output(filePath);

            if (!output.is_open())
            {
                return false;
            }

            output << data.dump(4);

            return output.good();
        }
    }

    return false;
}
