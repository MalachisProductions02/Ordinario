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
        std::cerr << "No se pudo abrir el archivo del banco: ";

        return false;
    }

    json banco;

    try
    {
        input >> banco;
    }
    catch (...)
    {
        std::cerr << "Error al leer el archivo bancario. \n";
        return false;
    }

    input.close();

    bool tarjetaEncontrada = false;

    for (auto &tarjeta : banco["tarjetas"])
    {
        if (tarjeta["numero"] == cardNumber)
        {
            tarjetaEncontrada = true;

            if (tarjeta["nip"] != nip)
            {
                std::cout << "NIP incorrecto. \n";

                return false;
            }

            if (tarjeta["saldo"] < total)
            {
                std::cout << "Saldo insuficiente. \n";

                return false;
            }

            tarjeta["saldo"] = tarjeta["saldo"].get<double>() - total;

            std::ofstream output(bankFile);

            if (!output.is_open())
            {
                std::cerr << "No se pudo actualizar el saldo de la tarjeta. \n";
            }

            output << banco.dump(4);
            output.close();

            return true;
        }
    }

    if (!tarjetaEncontrada)
    {
        std::cout << "Tarjeta no encontrada. \n";
    }

    return false;
}
