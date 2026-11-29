#ifndef PRODUCTS_H
#define PRODUCTS_H

#include <string>

struct Product {
    int id;
    std::string nombre;
    std::string categoria;
    double precio;
    int stock;
};

Product* loadProducts(const std::string& filePath, int& count);

bool saveProducts(const std::string& filePath, const Product* products, int count);

void displayProducts(const Product* products, int count);

Product* findProduct(Product* products, int count, int id);

void freeProducts(Product* products);

#endif
