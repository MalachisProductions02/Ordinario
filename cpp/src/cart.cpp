#include "cart.h"

#include <iostream>
#include <iomanip>

// Inicia el carrito en 0's
void initializeCart(Cart& cart) {
    cart.items = nullptr;
    cart.cantidad = 0;
}

// Indica si se pudo agregar o no
bool addToCart(Cart& cart, Product* producto, int cantidad) {
    if (producto == nullptr || cantidad <= 0) // Si no existe la dirección o si no agregó nada
        return false;

    if (cantidad > producto->stock) { // Entra al puntero y revisa si hay stock
        std::cout << "\nNo hay stock suficiente.\n" << std::endl;
        return false;
    }

    // Recorre los juegos del carrito y si ya está en el carrito, añade la cantidad. 
    // Si sobrepasa el stock, avisa que no hay suficiente.
    for (int i = 0; i < cart.cantidad; i++) { 
        if (cart.items[i].producto->id == producto->id){
            int nuevaCantidad = cart.items[i].cantidad + cantidad;

            if (nuevaCantidad > producto->stock) {
                std::cout << "\nNo hay stock suficiente.\n" << std::endl;
                return false;

            
            }

            cart.items[i].cantidad = nuevaCantidad; // Actualiza la cantidad 
            cart.items[i].subtotal = producto->precio * nuevaCantidad; // Actualiza el subtotal de ese juego

            return true;
        }
    }

    CartItem* nuevosItems = new CartItem[cart.cantidad + 1]; // Si no está el juego, creas un arreglo de tamaño n+1

    for (int i = 0; i < cart.cantidad; i++)
        nuevosItems[i] = cart.items[i]; // Duplica todo en el nuevo arreglo

    // Añade el último juego
    nuevosItems[cart.cantidad].producto = producto;
    nuevosItems[cart.cantidad].cantidad = cantidad;
    nuevosItems[cart.cantidad].subtotal = producto->precio * cantidad;

    delete[] cart.items;

    cart.items = nuevosItems; // Redirecciona los items al nuevo arreglo
    cart.cantidad++;

    return true;
}

bool removeFromCart(Cart& cart, int productId) {
    int position = -1;

    for (int i = 0; i < cart.cantidad; i++) {
        if  (cart.items[i].producto->id == productId) {
            position = i;
            break; // Si encuentra el producto en el carrito
        }
    }

    if (position == -1) // Si no lo encuentra, se sale
        return false;

    CartItem* nuevosItems = nullptr;

    if (cart.cantidad > 1) {
        nuevosItems = new CartItem[cart.cantidad - 1];

        int j = 0;

        for (int i = 0; i < cart.cantidad; i++) {
            if (i != position) {
                nuevosItems[j++] = cart.items[i]; // Si no es el item que eliminó, lo agrega a la nueva lista
            }
        }
    }

    delete[] cart.items;

    cart.items = nuevosItems;
    cart.cantidad--;

    return true;
}

double calculateTotal(const Cart& cart) {
    double total = 0.0;

    for (int i = 0; i < cart.cantidad; i++)
        total += cart.items[i].subtotal; // Sumatoria del producto del subtotal de cada juego y su cantidad

    return total;
}

void displayCart(const Cart& cart) {
    if (cart.cantidad == 0) {
        std::cout << "\nEl carrito esta vacio.\n" << std::endl; // Si no hay nada en el carrito, lo indica
        return;
    }

    std::cout << "\n--- TU CARRITO ---\n";
    // Imprime los subtítulos
    std::cout << std::left
                << std::setw(8) << "ID"
                << std::setw(30) << "Producto"
                << std::setw(10) << "Cantidad"
                << std::setw(12) << "Subtotal"
                << "\n";

    // Imprime la info de cada subtítulo
    for (int i = 0; i < cart.cantidad; i++) {
        std::cout << std::left
                    << std::setw(8) << cart.items[i].producto->id
                    << std::setw(30) << cart.items[i].producto->nombre
                    << std::setw(10) << cart.items[i].cantidad
                    << std::setw(12) << std::fixed << std::setprecision(2)
                    << cart.items[i].subtotal << "\n";
    }

    std::cout << "-------------------------------\n";
    std::cout << "Total: $" << calculateTotal(cart) << "\n";
}

// Vacía el carrito
void freeCart(Cart& cart) {
    delete[] cart.items;

    cart.items = nullptr;
    cart.cantidad = 0;
}
