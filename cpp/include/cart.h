#ifndef CART_H
#define CART_H
#include "products.h"

// Cada videojuego, la cantidad y el subtotal
struct CartItem {
    Product* producto;
    int cantidad;
    double subtotal;
};

// El carrito total, con los diferentes videojuegos
struct Cart {
    CartItem* items;
    int cantidad;
};

// Inicia el carrito en 0's
void initializeCart(Cart& cart);

// Indica si se pudo agregar o no
bool addToCart(Cart& cart, Product* producto, int cantidad);

bool removeFromCart(Cart& cart, int productId);

double calculateTotal(const Cart& cart);

void displayCart(const Cart& cart);

void freeCart(Cart& cart);

#endif
