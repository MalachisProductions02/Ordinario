#ifndef CART_H
#define CART_H
#include "products.h"

struct CartItem {
    Product* producto;
    int cantidad;
    double subtotal;
};

#endif
