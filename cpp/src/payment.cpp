#include "payment.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <fstream>

using json = nlohmann::json;

double calculateTips(double subtotal, double percentage)
{
    if (subtotal < 0 || percentage < 0)
    {
        return 0.0;
    }

    return subtotal * (percentage / 100.0);
}

bool processCashPayment(double total, double received, double &change)
{
    change = 0.0;

    if (total < 0 || received < total)
    {
        return false;
    }

    change = received - total;

    return true;
}

bool processCardPayment(const std::string &cardNumber, const std::string &nip,
                        double total, const std::string &bankFile)
{
    std::ifstream input(bankFile);

    if (!input.is_open())
    {
        std::cerr << "No se pudo abrir el archivo del banco.\n";
        return false;
    }

    json banco;

    try
    {
        input >> banco;
    }
    catch (...)
    {
        std::cerr << "Error al leer el archivo bancario.\n";
        return false;
    }

    input.close();

    if (!banco.contains("tarjetas") || !banco["tarjetas"].is_array())
    {
        std::cerr << "Estructura del archivo bancario invalida.\n";
        return false;
    }

    for (auto &tarjeta : banco["tarjetas"])
    {
        if (tarjeta["numero"] == cardNumber)
        {
            if (tarjeta["nip"] != nip)
            {
                std::cout << "NIP incorrecto.\n";
                return false;
            }

            if (total <= 0 || tarjeta["saldo"].get<double>() < total)
            {
                std::cout << "Saldo insuficiente.\n";
                return false;
            }

            double saldoAnterior = tarjeta["saldo"].get<double>();
            double saldoNuevo = saldoAnterior - total;

            tarjeta["saldo"] = saldoNuevo;

            std::ofstream output(bankFile);

            if (!output.is_open())
            {
                std::cerr << "No se pudo actualizar el saldo de la tarjeta.\n";
                return false;
            }

            output << banco.dump(4);
            output.close();

            if (!output)
            {
                std::cerr << "Error al guardar el nuevo saldo.\n";
                return false;
            }

            std::cout << "\nPago con tarjeta aprobado.\n";
            std::cout << "Saldo anterior: $" << saldoAnterior << "\n";
            std::cout << "Cantidad descontada: $" << total << "\n";
            std::cout << "Saldo restante: $" << saldoNuevo << "\n";

            return true;
        }
    }

    std::cout << "Tarjeta no encontrada.\n";
    return false;
}
