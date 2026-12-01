
#include <iostream>
#include "products.h"
#include "cart.h"
#include "payment.h"
#include "sales.h"
#include <limits>

void showMenu();
bool showInteger(int& value);

int main() {
    int cantidadProductos = 0;

    Product* productos = loadProducts(
        "data/productos.json",
        cantidadProductos
    );

    if (productos == nullptr)
    {
        std::cerr << "No se pudo cargar el catalogo.\n";
        return 1;
    }

    Cart carrito;
    initializeCart(carrito);

    int opcion = 0;
    bool execute = true;

    while (execute)
    {
        showMenu();
        std::cin >> opcion;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            std::cout << "\nEntrada invalida.\n";
            continue;
        }

        switch (opcion)
        {
            case 1:
            {
                displayProducts(productos, cantidadProductos);
                break;
            }

            case 2:
            {
                int id;
                int cantidad;

                std::cout << "\nIngrese el ID del producto: ";

                if (!showInteger(id)) {
                    std::cout << "ID invalido.\n";
                    break;
                }

                std::cout << "Ingrese una cantidad: ";

                if (!showInteger(cantidad)) {
                    std::cout << "Cantidad invalida.\n";
                    break;
                }

                if (cantidad <= 0) {
                    std::cout << "La cantidad debe ser mayor que cero.\n";
                    break;
                }

                Product* producto = findProduct(productos, cantidadProductos, id);

                if (producto == nullptr) {
                    std::cout << "Producto no encontrado.\n";
                    break;
                }

                if (addToCart(carrito, producto, cantidad)) {
                    std::cout << "\nProducto agregado al carrito.\n";
                }
                else {
                    std::cout << "\nNo se pudo agregar el producto. Revisar existencia.\n";
                }

                break;
            }

            case 3:
            {
                displayCart(carrito);
                break;
            }

            case 4:
            {
                int id;

                std::cout << "\nIngrese el ID del producto que desea eliminar: ";

                if (!showInteger(id)) {
                    std::cout << "ID invalido.\n";
                    break;
                }

                if (removeFromCart(carrito, id))
                {
                    std::cout << "\nProducto eliminado del carrito.\n";
                }
                else
                {
                    std::cout << "\nEl producto no esta en el carrito.\n";
                }

                break;
            }

            case 5:
            {
                if (carrito.cantidad == 0) {
                    std::cout << "\nEl carrito se encuentra vacio.\n";
                    break;
                }

                double subtotal = calculateTotal(carrito);
                double porcentaje = 0.0;
                double propina = 0.0;
                double total = 0.0;
                double recibido = 0.0;
                double cambio = 0.0;

                int opcionPropina;
                bool propinaValida = true;

                std::cout << "\n--- PAGO ---\n";
                std::cout << "Subtotal $" << subtotal << "\n";

                std::cout << "\n¿Desea agregar propina?\n";
                std::cout << "1. 10%\n";
                std::cout << "2. 15%\n";
                std::cout << "3. 20%\n";
                std::cout << "4. Personalizada\n";
                std::cout << "Opcion: ";

                if (!showInteger(opcionPropina)) {
                    std::cout << "Opcion invalida.\n";
                    break;
                }

                switch (opcionPropina) {
                    case 1:
                        porcentaje = 10;
                        break;

                    case 2:
                        porcentaje = 15;
                        break;

                    case 3:
                        porcentaje = 20;
                        break;

                    case 4:
                    {
                        int porcentajePersonalizado;

                        std::cout << "Ingrese el porcentaje: ";

                        if (!showInteger(porcentajePersonalizado) ||
                            porcentajePersonalizado < 0) {

                            std::cout << "Porcentaje invalido.\n";
                            propinaValida = false;
                        }
                        else {
                            porcentaje = porcentajePersonalizado;
                        }

                        break;
                    }

                    default:
                        std::cout << "Opcion invalida.\n";
                        propinaValida = false;
                        break;
                }

                if (!propinaValida) {
                    break;
                }

                propina = calculateTips(subtotal, porcentaje);
                total = subtotal + propina;

                std::cout << "\nPropina $" << propina << "\n";
                std::cout << "Total $" << total << "\n";

                std::cout << "\nIngrese el dinero $";

                if (!(std::cin >> recibido)) {
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(),
                        '\n'
                    );

                    std::cout << "Cantidad invalida.\n";
                    break;
                }

                if (processCashPayment(total, recibido, cambio)) {
                    bool inventarioValido = true;

                    for (int i = 0; i < carrito.cantidad; i++) {
                        Product* producto = carrito.items[i].producto;

                        if (producto == nullptr ||
                            producto->stock < carrito.items[i].cantidad) {

                            inventarioValido = false;
                            break;
                        }
                    }

                    if (!inventarioValido) {
                        std::cout << "\nNo hay suficiente inventario para completar la compra.\n";
                        break;
                    }

                    for (int i = 0; i < carrito.cantidad; i++) {
                        carrito.items[i].producto->stock -=
                            carrito.items[i].cantidad;
                    }

                    if (saveProducts("data/productos.json", productos, cantidadProductos)) {
                        if (registerSale(carrito, subtotal, propina, total,
                            "Efectivo", "Empleado pendiente", "data/historial_ventas.json",
                            "tickets")) {
                                std::cout << "\nCompra confirmada.\n";
                                std::cout << "El pago se ha confirmado correctamente.\n";
                                std::cout << "Cambio $" << cambio << "\n";
                                std::cout << "Se generó el ticket correctamente.\n";

                                freeCart(carrito);
                            }
                            else {
                                std::cout << "\nError al registrar la venta.\n";
                            }
                    }
                    else {
                        for (int i = 0; i < carrito.cantidad; i++) {
                            carrito.items[i].producto->stock +=
                                carrito.items[i].cantidad;
                        }

                        std::cout << "\nError al actualizar el inventario.\n";
                    }
                }
                else {
                    std::cout << "\nPago rechazado. No hay suficiente dinero.\n";
                }

                break;
            }

            case 6:
            {
                std::cout << "\nCompra cancelada.\n";
                freeCart(carrito);
                execute = false;
                break;
            }

            default:
            {
                std::cout << "\nOpcion no valida.\n";
                break;
            }
        }
    }

    freeCart(carrito);
    freeProducts(productos);

    return 0;
}

void showMenu() {
    std::cout << "\n--- MALACHIS STORE ---\n";
    std::cout << "-------------------------\n";
    std::cout << "Seleccione una opcion: \n";
    std::cout << "-------------------------\n";
    std::cout << "1. Mostrar catalogo\n";
    std::cout << "2. Agregar producto al carrito\n";
    std::cout << "3. Mostrar carrito\n";
    std::cout << "4. Eliminar producto del carrito\n";
    std::cout << "5. Finalizar compra\n";
    std::cout << "6. Cancelar compra\n";
}

bool showInteger(int& value) {
    std::cin >> value;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        return false;
    }

    return true;
}
