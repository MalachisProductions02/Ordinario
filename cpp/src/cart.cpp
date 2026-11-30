#include "cart.h"

#include <iostream>
#include <iomanip>

void initializeCart(Cart& cart) {
    cart.items = nullptr;
    cart.cantidad = 0;
}

bool addToCart(Cart& cart, Product* producto, int cantidad) {
    if (producto == nullptr || cantidad <= 0)
        return false;

    if (cantidad > producto->stock) {
        std::cout << "\nNo hay stock suficiente.\n" << std::endl;
        return false;
    }

    for (int i = 0; i < cart.cantidad; i++) {
        if (cart.items[i].producto->id == producto->id){
            int nuevaCantidad = cart.items[i].cantidad + cantidad;

            if (nuevaCantidad > producto->stock) {
                std::cout << "\nNo hay stock suficiente.\n" << std::endl;
                return false;

            
            }

            cart.items[i].cantidad = nuevaCantidad;
            cart.items[i].subtotal = producto->precio * nuevaCantidad;

            return true;
        }
    }

    CartItem* nuevosItems = new CartItem[cart.cantidad + 1];

    for (int i = 0; i < cart.cantidad; i++)
        nuevosItems[i] = cart.items[i];

    nuevosItems[cart.cantidad].producto = producto;
    nuevosItems[cart.cantidad].cantidad = cantidad;
    nuevosItems[cart.cantidad].subtotal = producto->precio * cantidad;

    delete[] cart.items;

    cart.items = nuevosItems;
    cart.cantidad++;

    return true;
}

bool removeFromCart(Cart& cart, int productId) {
    int position = -1;

    for (int i = 0; i < cart.cantidad; i++) {
        if  (cart.items[i].producto->id == productId) {
            position = i;
            break;
        }
    }

    if (position == -1)
        return false;

    CartItem* nuevosItems = nullptr;

    if (cart.cantidad > 1) {
        nuevosItems = new CartItem[cart.cantidad - 1];

        int j = 0;

        for (int i = 0; i < cart.cantidad; i++) {
            if (i != position) {
                nuevosItems[j++] = cart.items[i];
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
        total += cart.items[i].subtotal;

    return total;
}

void displayCart(const Cart& cart) {
    if (cart.cantidad == 0) {
        std::cout << "\nEl carrito esta vacio.\n" << std::endl;
        return;
    }

    std::cout << "\n--- TU CARRITO ---\n";
    std::cout << std::left
                << std::setw(8) << "ID"
                << std::setw(30) << "Producto"
                << std::setw(10) << "Cantidad"
                << std::setw(12) << "Subtotal"
                << "\n";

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

void freeCart(Cart& cart) {
    delete[] cart.items;

    cart.items = nullptr;
    cart.cantidad = 0;
}
