#ifndef CART_H
#define CART_H
#include "products.h"

struct CartItem {
    Product* producto;
    int cantidad;
    double subtotal;
};

struct Cart {
    CartItem* items;
    int cantidad;
};

void initializeCart(Cart& cart);

bool addToCart(Cart& cart, Product* producto, int cantidad);

bool removeFromCart(Cart& cart, int productId);

double calculateTotal(const Cart& cart);

void displayCart(const Cart& cart);

void freeCart(Cart& cart);

#endif
