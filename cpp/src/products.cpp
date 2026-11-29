#include "products.h"

#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

Product* loadProducts(const std::string& filePath, int& count)
{
    std::ifstream archivo(filePath);

    if (!archivo.is_open())
    {
        std::cerr << "No se pudo abrir el archivo: " << filePath << std::endl;

        count = 0;
        return nullptr;
    }

    json datos;

    try
    {
        archivo >> datos;
    }
    catch (const json::parse_error& error)
    {
        std::cerr << "Error al interpretar el JSON: " << error.what() << std::endl;

        count = 0;
        return nullptr;
    }

    if (!datos.contains("productos") ||
        !datos["productos"].is_array())
    {
        std::cerr << "El JSON no contiene un arreglo de productos válido." << std::endl;

        count = 0;
        return nullptr;
    }

    json lista = datos["productos"];

    count = static_cast<int>(lista.size());

    if (count == 0)
    {
        std::cerr << "El catálogo está vacío." << std::endl;
        return nullptr;
    }

    Product* productos = new Product[count];

    try
    {
        for (int i = 0; i < count; i++)
        {
            productos[i].id = lista[i]["id"].get<int>();
            productos[i].nombre = lista[i]["nombre"].get<std::string>();
            productos[i].categoria = lista[i]["categoria"].get<std::string>();
            productos[i].precio = lista[i]["precio"].get<double>();
            productos[i].stock = lista[i]["stock"].get<int>();
        }
    }
    catch (const json::exception& error)
    {
        std::cerr << "Error en los datos del producto: " << error.what() << std::endl;

        delete[] productos;
        count = 0;

        return nullptr;
    }

    return productos;
}

bool saveProducts(
    const std::string& filePath,
    const Product* products,
    int count
)
{
    if (products == nullptr || count <= 0) {
        std::cerr << "No hay productos para guardar." << std::endl;

        return false;
    }

    json datos;

    datos["productos"] = json::array();

    for (int i = 0; i < count; i++)
    {
        json producto;

        producto["id"] = products[i].id;
        producto["nombre"] = products[i].nombre;
        producto["categoria"] = products[i].categoria;
        producto["precio"] = products[i].precio;
        producto["stock"] = products[i].stock;

        datos["productos"].push_back(producto);
    }

    std::ofstream archivo(filePath);

    if (!archivo.is_open()) {
        std::cerr << "No se pudo guardar el archivo: " << filePath << std::endl;

        return false;
    }

    archivo << datos.dump(4);

    archivo.close();

    return true;
}

void displayProducts(const Product* products, int count)
{
    if (products == nullptr || count <= 0)
    {
        std::cout << "No hay productos disponibles." << std::endl;
        return;
    }

    std::cout << "\n--- MALACHIS STORE ---\n";
    std::cout << "\n--- CATALOGO ---\n";

    for (int i = 0; i < count; i++)
    {
        std::cout << "ID: " << products[i].id << std::endl;
        std::cout << "Nombre: " << products[i].nombre << std::endl;
        std::cout << "Categoria: " << products[i].categoria << std::endl;
        std::cout << "Precio: $" << products[i].precio << std::endl;
        std::cout << "Stock: " << products[i].stock << std::endl;
        std::cout << "-------------------------" << std::endl;
    }
}

Product* findProduct(Product* products, int count, int id)
{
    for (int i = 0; i < count; i++)
    {
        if (products[i].id == id)
        {
            return &products[i];
        }
    }

    return nullptr;
}

void freeProducts(Product* products)
{
    delete[] products;
}
