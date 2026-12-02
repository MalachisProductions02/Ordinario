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

bool registerSale( //Registra una venta en el historial de ventas y genera un ticket de la venta, tomando como parametros el carrito de compras, el subtotal, la propina, el total, el metodo de pago, el nombre del empleado que realizo la venta, la ruta del archivo de historial de ventas y la ruta del directorio donde se guardaran los tickets.
    const Cart& cart,
    double subtotal, double tip, double total,
    const std::string& paymentMethod, const std::string& employee,
    const std::string& historyPath, const std::string& ticketsDirectory
    
) {
    if (cart.cantidad <= 0) { //Verifica que el carrito de compras no este vacio, de lo contrario se retorna false.
        return false;
    }

    auto now = std::chrono::system_clock::now(); //Obtiene la fecha y hora actual del sistema para generar un ID unico para la venta y para registrar la fecha y hora de la venta en el historial de ventas y en el ticket de la venta.
    auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()
    ).count();

    std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
    std::tm* localTime = std::localtime(&currentTime);

    if (localTime == nullptr) { //Verifica que la fecha y hora actual se haya obtenido correctamente, de lo contrario se retorna false.
        return false;
    }

    std::ostringstream dateStream;

    dateStream << std::put_time(localTime, "%Y-%m-%d %H:%M:%S"); //Formatea la fecha y hora actual en un formato legible para registrar en el historial de ventas y en el ticket de la venta.

    std::string saleId = "VENTA_" + std::to_string(timestamp);

    json sale; //Crea un objeto JSON para almacenar los detalles de la venta, incluyendo el ID, fecha, empleado, metodo de pago, productos, subtotal, propina y total de la venta.

    sale["id"] = saleId;
    sale["fecha"] = dateStream.str();
    sale["empleado"] = employee;
    sale["metodo_pago"] = paymentMethod;
    sale["productos"] = json::array();
    sale["subtotal"] = subtotal;
    sale["propina"] = tip;
    sale["total"] = total;

    for (int i = 0; i < cart.cantidad; i++) { //Itera los producrtos en el carrito de compras y agrega los detalles de cada producto al objeto JSON de la venta, incluyendo el ID, nombre, cantidad, precio unitario y subtotal de cada producto.
        Product* producto = cart.items[i].producto;

        if (producto == nullptr) { //Valida que el puntero al producto no sea nulo, de lo contrario se retorna false.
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

    json history; //Crea un objeto JSON para almacenar el historial de ventas, que se cargara desde el archivo de historial de ventas si existe, o se inicializara como un arreglo vacio si no existe.

    if (fs::exists(historyPath)) { //Verifica si el archivo de historial de ventas existe, de ser asi se carga su contenido en el objeto JSON de historial de ventas, de lo contrario se inicializa como un arreglo vacio.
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

    history["ventas"].push_back(sale); //El push_back agrega la venta al arreglo de ventas en el objeto JSON de historial de ventas.

    std::error_code directoryError;

    fs::create_directories(ticketsDirectory, directoryError); //Determina si el directorio donde se guardaran los tickets de venta existe, de lo contrario se crea el directorio. Si ocurre un error al crear el directorio, se retorna false.

    if (directoryError) {
        return false;
    }
    
    std::string ticketPath = ticketsDirectory + "/" + saleId + ".txt";

    std::ofstream ticket(ticketPath);

    if (!ticket.is_open()) { //Validacion de que el archivo de ticket se haya abierto correctamente, de lo contrario se retorna false.
        return false;
    }

    ticket << "-------------------------------\n"; //Estructura del ticket de venta, incluyendo el ID de la venta, fecha, empleado, metodo de pago, detalles de los productos comprados, subtotal, propina y total de la venta.
    ticket << "---     MALACHIS STORE      ---\n";
    ticket << "-------------------------------\n";
    ticket << "Ticket: " << saleId << "\n";
    ticket << "Fecha: " << dateStream.str() << "\n";
    ticket << "Empleado: " << employee << "\n";
    ticket << "Metodo de pago: " << paymentMethod << "\n";
    ticket << "-------------------------------\n";

    ticket << std::fixed << std::setprecision(2); //Establece el formato de salida para los valores monetarios en el ticket de venta, mostrando dos decimales para representar centavos.

    for (int i = 0; i < cart.cantidad; i++) { //Itera los productos que se encuentren en el carrito de compras y agrega los detalles de cada producto al ticket de venta, incluyendo el nombre, cantidad, precio unitario y subtotal de cada producto.
        Product* producto = cart.items[i].producto;

        ticket << producto->nombre << "\n";
        ticket << "Cantidad: " << cart.items[i].cantidad << "\n";
        ticket << "Precio $" << producto->precio << "\n";
        ticket << "Subtotal $" << cart.items[i].subtotal << "\n";
        ticket << "-------------------------------\n";
    }

    ticket << "Subtotal $" << subtotal << "\n"; //Realiza el calculo del subtotal, propina y total de la venta y los agrega al ticket de venta.
    ticket << "Propina $" << tip << "\n";
    ticket << "TOTAL $" << total << "\n";
    ticket << "-------------------------------\n";
    ticket << "--- Gracias por su compra  ---\n";
    ticket << "-------------------------------\n";

    ticket.close();

    if (!ticket) { //Validacion de que el ticket se haya guardado correctamente, de lo contrario se elimina el archivo de ticket y se retorna false.
        fs::remove(ticketPath, directoryError);
        return false;
    }

    std::ofstream output(historyPath);

    if (!output.is_open()) { //Validacion de que el archivo de historial de ventas se haya abierto correctamente, de lo contrario se elimina el archivo y se retorna false.
        fs::remove(ticketPath, directoryError);
        return false;
    }

    try { // intenta realizar el guardado del archivo de historial de ventas, si ocurre un error se elimina el archivo de ticket y se retorna false.
        output << history.dump(4);
        output.close();

        if ((!output)) {
            fs::remove(ticketPath, directoryError);
            return false;
        }
    }
    catch (const std::exception& error) { //Comprobacion de que el guardado del archivo de historial de ventas se haya realizado correctamente, de lo contrario se elimina el archivo de ticket y se retorna false.
        std::cerr << "Error al guardar la venta. " << error.what() << "\n";
        
        fs::remove(ticketPath, directoryError);
        return false;
    }

    return true;
}
