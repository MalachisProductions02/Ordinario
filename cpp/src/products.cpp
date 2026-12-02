#include "products.h"

#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json; //Llamada a la libreria nlohmann/json.hpp para poder trabajar con archivos JSON.

Product* loadProducts(const std::string& filePath, int& count) //Puntero a la funcion loadProducts que carga los productos desde un archivo JSON y devuelve un arreglo de productos, ademas de actualizar la cantidad de productos cargados.
{
    std::ifstream archivo(filePath);

    if (!archivo.is_open()) //Validacion de que el archivo se haya abierto correctamente, de lo contrario se muestra un mensaje de error y se retorna un puntero nulo.
    {
        std::cerr << "No se pudo abrir el archivo: " << filePath << std::endl;

        count = 0;
        return nullptr;
    }

    json datos; //Se declara un objeto de tipo json para almacenar el contenido del archivo JSON.

    try //Comprobacion de que el contenido del archivo tenga un formato valido, de lo contrario se muestra un mensaje de error y se retorna un puntero nulo.
    {
        archivo >> datos;
    }
    catch (const json::parse_error& error)
    {
        std::cerr << "Error al interpretar el JSON: " << error.what() << std::endl;

        count = 0;
        return nullptr;
    }

    if (!datos.contains("productos") || //Valida que el contenido del archivo tenga un arreglo de productos valido, de lo contrario se muestra un mensaje de error.
        !datos["productos"].is_array())
    {
        std::cerr << "El JSON no contiene un arreglo de productos válido." << std::endl;

        count = 0;
        return nullptr;
    }

    json lista = datos["productos"]; //Se obtiene el arreglo de productos del objeto JSON.

    count = static_cast<int>(lista.size()); //Determina la cantidad de productos en el arreglo y se almacena en la variable count.

    if (count == 0) //Comprobacion de que el arreglo de productos no este vacio, de lo contrario se muestra un mensaje de error y se retorna.
    {
        std::cerr << "El catálogo está vacío." << std::endl;
        return nullptr;
    }

    Product* productos = new Product[count]; //Llamada a new para crear un arreglo dinámico de productos con la cantidad determinada por count.

    try
    {
        for (int i = 0; i < count; i++) //Muestra la lista de productos cargados desde el archivo JSON, incluyendo el ID, nombre, categoria, precio y stock de cada producto.
        {
            productos[i].id = lista[i]["id"].get<int>();
            productos[i].nombre = lista[i]["nombre"].get<std::string>();
            productos[i].categoria = lista[i]["categoria"].get<std::string>();
            productos[i].precio = lista[i]["precio"].get<double>();
            productos[i].stock = lista[i]["stock"].get<int>();
        }
    }
    catch (const json::exception& error) //Validacion de que los datos del producto tengan un formato valido, de lo contrario se muestra un mensaje de error y se libera la memoria asignada al arreglo de productos.
    {
        std::cerr << "Error en los datos del producto: " << error.what() << std::endl;

        delete[] productos;
        count = 0;

        return nullptr;
    }

    return productos;
}

bool saveProducts( // Guarda los productos en un archivo JSON, tomando como parametros la ruta del archivo, el arreglo de productos y la cantidad de productos a guardar.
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

    for (int i = 0; i < count; i++) //Realiza un bucle para recorrer el arreglo de productos y guardar cada producto en el objeto JSON, incluyendo el ID, nombre, categoria, precio y stock de cada producto.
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

    if (!archivo.is_open()) { //Validacion de que el archivo se haya abierto correctamente, de lo contrario se muestra un mensaje de error y se retorna false.
        std::cerr << "No se pudo guardar el archivo: " << filePath << std::endl;

        return false;
    }

    archivo << datos.dump(4);

    archivo.close();

    return true;
}

void displayProducts(const Product* products, int count) //El programa muestra la lista de productos disponibles en el catalogo, incluyendo el ID, nombre, categoria, precio y stock de cada producto.
{
    if (products == nullptr || count <= 0) //Validacion de que el arreglo de productos no este vacio, de lo contrario se muestra un mensaje indicando que no hay productos disponibles.
    {
        std::cout << "No hay productos disponibles." << std::endl;
        return;
    }


    for (int i = 0; i < count; i++) //Con el bucle for se recorre el arreglo de productos y se muestran los detalles de cada producto en pantalla, incluyendo el ID, nombre, categoria, precio y stock de cada producto.
    {
        std::cout << "ID: " << products[i].id << std::endl;
        std::cout << "Nombre: " << products[i].nombre << std::endl;
        std::cout << "Categoria: " << products[i].categoria << std::endl;
        std::cout << "Precio: $" << products[i].precio << std::endl;
        std::cout << "Stock: " << products[i].stock << std::endl;
        std::cout << "-------------------------" << std::endl;
    }
}

Product* findProduct(Product* products, int count, int id) //Busca un producto en el arreglo de productos utilizando su ID, si se encuentra el producto se retorna un puntero al mismo, de lo contrario se retorna.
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

void freeProducts(Product* products) //Se utiliza para liberar la memoria asignada al arreglo de productos.
{
    delete[] products;
}
