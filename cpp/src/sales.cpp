#include "sales.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <chrono>
#include <ctime>
#include <filesystem>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
namespace fs = std::filesystem;

bool registerSale(
    const Cart& cart,
    double subtotal, double tip, double total,
    const std::string& paymentMethod, const std::string& employee,
    const std::string& historyPath, const std::string& ticketsDirectory
    
) {
    if (cart.cantidad <= 0) {
        return false;
    }

    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()
    ).count();

    std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
    std::tm* localTime = std::localtime(&currentTime);

    if (localTime == nullptr) {
        return false;
    }

    std::ostringstream dateStream;

    dateStream << std::put_time(localTime, "%Y-%m-%d %H:%M:%S");

    std::string saleId = "VENTA_" + std::to_string(timestamp);

    json sale;

    sale["id"] = saleId;
    sale["fecha"] = dateStream.str();
    sale["empleado"] = employee;
    sale["metodo_pago"] = paymentMethod;
    sale["productos"] = json::array();
    sale["subtotal"] = subtotal;
    sale["propina"] = tip;
    sale["total"] = total;

    for (int i = 0; i < cart.cantidad; i++) {
        Product* producto = cart.items[i].producto;

        if (producto == nullptr) {
            return false;
        }

        json item;

        item["id"] = producto->id;
        item["nombre"] = producto->nombre;
        item["cantidad"] = cart.items[i].cantidad;
        item["precio_unitario"] = producto->precio;
        item["subtotal"] = cart.items[i].subtotal;

        sale["productos"].push_back(item);
    }

    json history;

    if (fs::exists(historyPath)) {
        try {
            std::ifstream input(historyPath);

            if (!input.is_open()) {
                return false;
            }

            input >> history;
            input.close();
        }
        catch (const std::exception& error) {
            std::cerr << "Error al leer el historial de ventas: " << error.what() << "\n";
            return false;
        }
    }
    else {
        history["ventas"] = json::array();
    }
    if (!history.contains("ventas") || !history["ventas"].is_array()) {
        return false;
    }

    history["ventas"].push_back(sale);

    std::error_code directoryError;

    fs::create_directories(ticketsDirectory, directoryError);

    if (directoryError) {
        return false;
    }
    
    std::string ticketPath = ticketsDirectory + "/" + saleId + ".txt";

    std::ofstream ticket(ticketPath);

    if (!ticket.is_open()) {
        return false;
    }

    ticket << "-------------------------------\n";
    ticket << "---     MALACHIS STORE      ---\n";
    ticket << "-------------------------------\n";
    ticket << "Ticket: " << saleId << "\n";
    ticket << "Fecha: " << dateStream.str() << "\n";
    ticket << "Empleado: " << employee << "\n";
    ticket << "Metodo de pago: " << paymentMethod << "\n";
    ticket << "-------------------------------\n";

    ticket << std::fixed << std::setprecision(2);

    for (int i = 0; i < cart.cantidad; i++) {
        Product* producto = cart.items[i].producto;

        ticket << producto->nombre << "\n";
        ticket << "Cantidad: " << cart.items[i].cantidad << "\n";
        ticket << "Precio $" << producto->precio << "\n";
        ticket << "Subtotal $" << cart.items[i].subtotal << "\n";
        ticket << "-------------------------------\n";
    }

    ticket << "Subtotal $" << subtotal << "\n";
    ticket << "Propina $" << tip << "\n";
    ticket << "TOTAL $" << total << "\n";
    ticket << "-------------------------------\n";
    ticket << "--- Gracias por su compra  ---\n";
    ticket << "-------------------------------\n";

    ticket.close();

    if (!ticket) {
        fs::remove(ticketPath, directoryError);
        return false;
    }

    std::ofstream output(historyPath);

    if (!output.is_open()) {
        fs::remove(ticketPath, directoryError);
        return false;
    }

    try {
        output << history.dump(4);
        output.close();

        if ((!output)) {
            fs::remove(ticketPath, directoryError);
            return false;
        }
    }
    catch (const std::exception& error) {
        std::cerr << "Error al guardar la venta. " << error.what() << "\n";
        
        fs::remove(ticketPath, directoryError);
        return false;
    }

    return true;
}
