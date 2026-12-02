#include "payment.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <fstream>

using json = nlohmann::json;

double calculateTips(double subtotal, double percentage)
{
    if (subtotal < 0 || percentage < 0)
    {
        return 0.0; // Si no hay propina, devuelve $0
    }

    return subtotal * (percentage / 100.0); // Si hay, calcula la propina
}

bool processCashPayment(double total, double received, double &change)
{
    change = 0.0;

    if (total < 0 || received < total) // Si el total es negativo o no supera la cuenta
    {
        return false;
    }

    change = received - total; // Devuelve el cambio

    return true;
}

// Procesa un pago con tarjeta
bool processCardPayment(const std::string &cardNumber, const std::string &nip,
                        double total, const std::string &bankFile)
{
    // Abre el archivo del banco en modo lectura
    std::ifstream input(bankFile);

    if (!input.is_open())
    {
        std::cerr << "No se pudo abrir el archivo del banco.\n";
        return false;
    }

    json banco;

    // Intenta interpretar el contenido del archivo json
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

    // Verifica que exista la clave tarjetas y que sea un arreglo válido
    if (!banco.contains("tarjetas") || !banco["tarjetas"].is_array())
    {
        std::cerr << "Estructura del archivo bancario invalida.\n";
        return false;
    }

    for (auto &tarjeta : banco["tarjetas"])
    {
        // Busca la tarjeta que coincida con el número ingresado
        if (tarjeta["numero"] == cardNumber)
        {
            // Valida que el NIP sea correcto
            if (tarjeta["nip"] != nip)
            {
                std::cout << "NIP incorrecto.\n";
                return false;
            }

            // Verifica que el monto a cobrar sea válido y que haya saldo suficiente
            if (total <= 0 || tarjeta["saldo"].get<double>() < total)
            {
                std::cout << "Saldo insuficiente.\n";
                return false;
            }

            // Calcula y actualiza el nuevo saldo dentro del objeto JSON en memoria
            double saldoAnterior = tarjeta["saldo"].get<double>();
            double saldoNuevo = saldoAnterior - total;

            tarjeta["saldo"] = saldoNuevo;

            std::ofstream output(bankFile);

            if (!output.is_open())
            {
                std::cerr << "No se pudo actualizar el saldo de la tarjeta.\n";
                return false;
            }

            // Escribe el json
            output << banco.dump(4);
            output.close();

            // Confirma que no hubo errores
            if (!output)
            {
                std::cerr << "Error al guardar el nuevo saldo.\n";
                return false;
            }

            // Muestra el comprobante de la transacción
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
