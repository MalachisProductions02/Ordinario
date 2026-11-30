#include <iostream>
#include "products.h"
#include "cart.h"
#include <limits>

void showMenu();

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
                std::cin >> id;

                std::cout << "Ingrese la cantidad: ";
                std::cin >> cantidad;

                Product* producto = findProduct(
                    productos,
                    cantidadProductos,
                    id
                );

                if (producto == nullptr)
                {
                    std::cout << "\nProducto no encontrado.\n";
                }
                else if (addToCart(carrito, producto, cantidad))
                {
                    std::cout << "\nProducto agregado correctamente.\n";
                }
                else
                {
                    std::cout << "\nNo se pudo agregar el producto.\n";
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
                std::cin >> id;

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
                std::cout << "\nLa funcion de pago se implementara en el siguiente sprint.\n";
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
