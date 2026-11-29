#include <iostream>
#include "products.h"

int main() {
    int cantidadProductos = 0;
    int idBuscado;

    Product* productos = loadProducts("data/productos.json", cantidadProductos);

    if (productos == nullptr) {
        std::cerr << "No se pudo cargar el catálogo de productos." << std::endl;

        return 1;
    }

    displayProducts(productos, cantidadProductos);

    std::cout << "\n Ingrese el juego que desea buscar mediante su ID: ";
    std::cin >> idBuscado;

    Product* encontrado = findProduct(
        productos,
        cantidadProductos,
        idBuscado
    );

    if (encontrado != nullptr) {
        std::cout << "\n--- PRODUCTO ENCONTRADO ---\n";
        std::cout << "ID: " << encontrado->id << "\n";
        std::cout << "Nombre: " << encontrado->nombre << "\n";
        std::cout << "Categoria: " << encontrado->categoria << "\n";
        std::cout << "Precio: $" << encontrado->precio << "\n";
        std::cout << "Stock: " << encontrado->stock << "\n";

        if (encontrado->stock >= 2) {
            encontrado->stock -= 2;

            std::cout << "\nStock actualizado: " << encontrado->stock << std::endl;

            if (saveProducts("data/productos.json", productos, cantidadProductos)) {
                std::cout << "Catalogo guardado correctamente." << std::endl;
            }
            else {
                std::cout << "No hay suficiente stock para realizar la compra." << std::endl;
            }
        }

    } else {
        std::cout << "\nProducto con ID " << idBuscado << " no encontrado en el catálogo.\n";
    }

    freeProducts(productos);

    return 0;
}
