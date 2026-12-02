
#include <iostream>
#include "products.h"
#include "cart.h"
#include "payment.h"
#include "sales.h"
#include "employees.h"
#include <limits>
#include <fstream>
#include <iomanip>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// HOLA

void showMenu(const std::string &rol);
bool showInteger(int &value); 

int main()
{
    int cantidadProductos = 0; // Sin productos

    // Lee la info del empleado y permite o niega el acceso
    int idEmpleado;
    std::string password;
    Employee empleado;

    Product *productos = loadProducts(
        "data/productos.json",
        cantidadProductos);

    if (productos == nullptr)
    {
        std::cerr << "No se pudo cargar el catalogo.\n";
        return 1;
    }

    std::cout << "\n--- INICIO DE SESION ---\n";
    std::cout << "ID de empleado: ";

    if (!showInteger(idEmpleado))
    {
        std::cout << "ID invalido.\n";

        freeProducts(productos);

        return 1;
    }

    std::cout << "Password: ";
    std::cin >> password;

    if (!authenticateEmployee("data/empleados.json", idEmpleado, password, empleado))
    {
        std::cout << "\nCredenciales incorrectas.\n";

        freeProducts(productos);

        return 1;
    }

    std::cout << "\nBienvenido, " << empleado.nombre << ".\n";
    std::cout << "Rol: " << empleado.rol << ".\n";

    Cart carrito;
    initializeCart(carrito); // Inicializa el carrito

    int opcion = 0;
    bool execute = true;

    // Mientras se ejecute
    while (execute)
    {
        // Muestra el menu de opciones
        showMenu(empleado.rol);
        std::cin >> opcion;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n');

            std::cout << "\nEntrada invalida.\n";
            continue;
        }

        switch (opcion)
        {
            // Muestra los productos
        case 1:
        {
            displayProducts(productos, cantidadProductos);
            break;
        }

        // Busca un producto y lo agrega
        case 2:
        {
            int id;
            int cantidad;

            std::cout << "\nIngrese el ID del producto: ";

            if (!showInteger(id))
            {
                std::cout << "ID invalido.\n";
                break;
            }

            std::cout << "Ingrese una cantidad: ";

            if (!showInteger(cantidad))
            {
                std::cout << "Cantidad invalida.\n"; // Si no es una cantidad válida, la rebota
                break;
            }

            if (cantidad <= 0)
            {
                std::cout << "La cantidad debe ser mayor que cero.\n"; // Si la cantidad es menor o igual a 0, la rebota
                break;
            }

            Product *producto = findProduct(productos, cantidadProductos, id);

            if (producto == nullptr)
            {
                std::cout << "Producto no encontrado.\n"; // Si el id no coincide, lo rebota
                break;
            }

            if (addToCart(carrito, producto, cantidad))
            {
                std::cout << "\nProducto agregado al carrito.\n"; // Si funciona, se agrega
            }
            else
            {
                std::cout << "\nNo se pudo agregar el producto. Revisar existencia.\n"; // No se agrega si no se pudo
            }

            break;
        }

        // Muestra el carrito
        case 3:
        {
            displayCart(carrito);
            break;
        }

        // Elimina un producto
        case 4:
        {
            int id;

            std::cout << "\nIngrese el ID del producto que desea eliminar: ";

            if (!showInteger(id))
            {
                std::cout << "ID invalido.\n";
                break;
            }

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

        // Procesa el pago
        case 5:
        {
            if (carrito.cantidad == 0)
            {
                std::cout << "\nEl carrito se encuentra vacio.\n";
                break;
            }

            double subtotal = calculateTotal(carrito);
            double porcentaje = 0.0;
            double propina = 0.0;
            double total = 0.0;
            double recibido = 0.0;
            double cambio = 0.0;

            int opcionPropina;
            int metodoPago;
            bool propinaValida = true;
            bool pagoExitoso = false;

            std::cout << "\n--- PAGO ---\n";
            std::cout << "Subtotal $" << subtotal << "\n";

            std::cout << "\n¿Desea agregar propina?\n";
            std::cout << "1. 10%\n";
            std::cout << "2. 15%\n";
            std::cout << "3. 20%\n";
            std::cout << "4. Personalizada\n";
            std::cout << "Opcion: ";

            // Calcula la propina dependiendo de la opcion que escoja
            if (!showInteger(opcionPropina))
            {
                std::cout << "Opcion invalida.\n";
                break;
            }

            switch (opcionPropina)
            {
            case 1:
                porcentaje = 10;
                break;

            case 2:
                porcentaje = 15;
                break;

            case 3:
                porcentaje = 20;
                break;

            case 4:
            {
                int porcentajePersonalizado;

                std::cout << "Ingrese el porcentaje: ";

                if (!showInteger(porcentajePersonalizado) ||
                    porcentajePersonalizado < 0)
                {

                    std::cout << "Porcentaje invalido.\n";
                    propinaValida = false;
                }
                else
                {
                    porcentaje = porcentajePersonalizado;
                }

                break;
            }

            default:
                std::cout << "Opcion invalida.\n";
                propinaValida = false;
                break;
            }

            if (!propinaValida)
            {
                break;
            }

            propina = calculateTips(subtotal, porcentaje);
            total = subtotal + propina;

            std::cout << "\nPropina $" << propina << "\n";
            std::cout << "Total $" << total << "\n";

            std::cout << "\n--- METODO DE PAGO ---\n";
            std::cout << "1. Efectivo\n";
            std::cout << "2. Tarjeta\n";
            std::cout << "Elige: ";

            // Paga
            if (!showInteger(metodoPago))
            {
                std::cout << "Opcion Invalida.\n";
                break;
            }

            std::string nombreMetodo = "";

            // Efectivo
            if (metodoPago == 1)
            {
                std::cout << "\nIngrese el dinero $";

                if (!(std::cin >> recibido))
                {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    std::cout << "Cantidad invalida.\n";
                    break;
                }

                pagoExitoso = processCashPayment(total, recibido, cambio);
                nombreMetodo = "Efectivo";
            }
            // Tarjeta
            else if (metodoPago == 2)
            {
                std::string numeroTarjeta;
                std::string nip;

                std::cout << "\nIngrese el numero de la tarjeta: ";
                std::cin >> numeroTarjeta;

                std::cout << "Ingrese el NIP: ";
                std::cin >> nip;

                pagoExitoso = processCardPayment(numeroTarjeta, nip, total, "data/banco.json");

                nombreMetodo = "Tarjeta";
            }
            else
            {
                std::cout << "Metodo de pago invalido.\n";
                break;
            }

            // Verifica el pago
            if (pagoExitoso)
            {
                bool inventarioValido = true;

                for (int i = 0; i < carrito.cantidad; i++)
                {
                    Product *producto = carrito.items[i].producto;

                    if (producto == nullptr || producto->stock < carrito.items[i].cantidad)
                    {
                        inventarioValido = false;
                        break;
                    }
                }

                if (!inventarioValido)
                {
                    std::cout << "\nNo hay suficiente inventario para completar la compra.\n";
                    break;
                }

                for (int i = 0; i < carrito.cantidad; i++)
                {
                    carrito.items[i].producto->stock -= carrito.items[i].cantidad;
                }

                if (saveProducts("data/productos.json", productos, cantidadProductos))
                {
                    if (registerSale(carrito, subtotal, propina, total, nombreMetodo,
                                     empleado.nombre, "data/historial_ventas.json", "tickets"))
                    {
                        std::cout << "\nCompra confirmada.\n";
                        std::cout << "El pago se ha realizado correctamente.\n";

                        if (metodoPago == 1)
                        {
                            std::cout << "Cambio $" << cambio << "\n";
                        }

                        std::cout << "Se genero el ticket correctamente.\n";

                        freeCart(carrito);
                    }
                    else
                    {
                        std::cout << "\nError al registrar la venta.\n";
                    }
                }
                else
                {
                    for (int i = 0; i < carrito.cantidad; i++)
                    {
                        carrito.items[i].producto->stock += carrito.items[i].cantidad;
                    }

                    std::cout << "\nError al actualizar el inventario.\n";
                }
            }
            else
            {
                std::cout << "\nPago rechazado.\n";
            }
            break;
        }

        case 6:
        {
            std::cout << "\nCompra cancelada.\n";
            freeCart(carrito);
            execute = false;
            break;
        }

        case 7:
        {
            if (empleado.rol != "gerente")
            {
                std::cout << "\nAcceso denegado. Se requieren permisos de gerente.\n";
                break;
            }

            int opcionEmpleado;

            std::cout << "\n--- ADMINISTRACION DE EMPLEADOS ---\n";
            std::cout << "1. Registrar empleado\n";
            std::cout << "2. Eliminar empleado\n";
            std::cout << "3. Modificar empleado\n";
            std::cout << "Elige una opcion: ";

            if (!showInteger(opcionEmpleado))
            {
                std::cout << "Opcion invalida\n";
                break;
            }

            if (opcionEmpleado == 1)
            {
                Employee nuevoEmpleado;

                std::cout << "\nID: ";
                if (!showInteger(nuevoEmpleado.id))
                {
                    std::cout << "ID invalido.\n";
                    break;
                }

                std::cout << "Nombre: ";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::getline(std::cin, nuevoEmpleado.nombre);

                std::cout << "Password.\build: ";
                std::cin >> nuevoEmpleado.password;

                std::cout << "Rol (gerente/cajero): ";
                std::cin >> nuevoEmpleado.rol;

                if (addEmployee("data/empleados.json", nuevoEmpleado))
                {
                    std::cout << "\nEmpleado registrado correctamente.\n";
                }
                else
                {
                    std::cout << "\nNo se pudo registrar al empleado. Verifica el ID y el rol.\n";
                }
            }
            else if (opcionEmpleado == 2)
            {
                int idEliminar;

                std::cout << "\nID del empleado que desea eliminar: ";

                if (!showInteger(idEliminar))
                {
                    std::cout << "ID invalido.\n";
                    break;
                }

                if (removeEmployee("data/empleados.json", idEliminar))
                {
                    std::cout << "\nEmpleado eliminado correctamente.\n";
                }
                else
                {
                    std::cout << "\nNo se pudo encontrar o eliminar el empleado.\n";
                }
            }
            else if (opcionEmpleado == 3)
            {
                Employee empleadoActualizado;
                int idModificar;

                std::cout << "\nID del empleado que desea modificar: ";

                if (!showInteger(idModificar))
                {
                    std::cout << "ID invalido.\n";
                    break;
                }

                std::cout << "Nuevo nombre: ";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::getline(std::cin, empleadoActualizado.nombre);

                std::cout << "Nueva contraseña: ";
                std::cin >> empleadoActualizado.password;

                std::cout << "Nuevo rol (gerente/cajero): ";
                std::cin >> empleadoActualizado.rol;

                if (updateEmployee("data/empleados.json", idModificar, empleadoActualizado))
                {
                    std::cout << "\nEmpleado actualizado correctamente.\n";
                }
                else
                {
                    std::cout << "\nNo se pudo actualizar el empleado. Verifica que el ID y el rol sean correctos.\n";
                }
            }
            else
            {
                std::cout << "\nOpcion invalida.\n";
            }

            break;
        }

        case 8:
        {
            int cantidadProductos = 0;

            if (empleado.rol != "gerente") {
                std::cout << "\nAcceeso denegado. Se requieren permisos de un gerente.\n";
                break;
            }

            Product* productos = loadProducts("data/productos.json", cantidadProductos);

            if (productos == nullptr) {
                std::cout << "\nNo se pudo cargar el catalogo.\n";
                break;
            }

            std::cout << "\n--- ALMACEN ---\n";
            displayProducts(productos, cantidadProductos);

            int idProducto;
            int opcionInventario;

            std::cout << "\nIngrese el ID del producto: ";

            if (!showInteger(idProducto)) {
                std::cout << "ID invalido.\n";
                freeProducts(productos);
                break;
            }

            Product* producto = findProduct(productos, cantidadProductos, idProducto);

            if (producto == nullptr) {
                std::cout << "\nProducto no encontrado.\n";
                freeProducts(productos);
                break;
            }

            std::cout << "\n--- INVTENTARIADO ---\n";
            std::cout << "1. Modificar precio.\n";
            std::cout << "2. Reabastecer stock\n";
            std::cout << "Elige una opcion: ";

            if (!showInteger(opcionInventario)) {
                std::cout << "Opcion iinvalida.\n";
                freeProducts(productos);
                break;
            }

            if (opcionInventario == 1) {
                double nuevoPrecio;

                std::cout << "\nPrecio actual $" << producto->precio << "\n";
                std::cout << "Ingrese el nuevo precio $";

                if (!(std::cin >> nuevoPrecio) || nuevoPrecio <= 0) {
                    std::cout << "\nPrecio invalido.\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    freeProducts(productos);
                    break;
                }

                producto->precio = nuevoPrecio;

                std::cout << "\nPrecio actualizado correctamente.\n";
            }
            else if (opcionInventario == 2) {
                int cantidad;

                std::cout << "\nStock actual: " << producto->stock << "\n";
                std::cout << "Ingrese la cantidad que desea agregar: ";

                if (!showInteger(cantidad) || cantidad <= 0) {
                    std::cout << "\nCantidad invalida.\n";
                    freeProducts(productos);
                    break;
                }

                productos->stock += cantidad;

                std::cout << "\nStock actualizado correctamente.\n";
                std::cout << "Nuevo stock: " << producto->stock << "\n";
            }
            else {
                std::cout << "\nOpcion invalida.\n";
                freeProducts(productos);
                break;
            }

            if (saveProducts("data/productos.json", productos, cantidadProductos)) {
                std::cout << "\nCambios guardados correctamente.\n";
            }
            else {
                std::cout << "\nNo se pudieron guardar los cambios.\n";
            }

            freeProducts(productos);


            break;
            
        }

        case 9:
        {
            if (empleado.rol != "gerente") {
                std::cout << "\nAcceso denegado. Se requieren permisos de gerente.\n";
                break;
            }

            std::ifstream archivoHistorial("data/historial_ventas.json");

            if (!archivoHistorial.is_open()) {
                std::cout << "\nNo se pudo abrir el historial de ventas.\n";
                break;
            }

            json historialVentas;

            try {
                archivoHistorial >> historialVentas;
            }
            catch (...) {
                std::cout << "\nError al leer el historial de ventas.\n";
            }

            archivoHistorial.close();

            if (!historialVentas.contains("ventas") || !historialVentas["ventas"].is_array()){
                std::cout << "\nEl historial de ventas no tiene un formato valido.\n";
                break;
            }

            int cantidadVentas = historialVentas["ventas"].size();
            double totalIngresos = 0.0;

            std::cout << "\n--- REPORTE DE VENTAS ---\n";

            if (cantidadVentas == 0) {
                std::cout << "\nNo hay ventas registradas.\n";
                break;
            }

            for (const auto& venta : historialVentas["ventas"]) {
                totalIngresos += venta.value("total", 0.0);
            }

            std::cout << "\nCantidad de ventas: " << cantidadVentas << "\n";
            std::cout << std::fixed << std::setprecision(2);
            std::cout << "Ingresos totales $" << totalIngresos << "\n";
            std::cout << "\n--- HISTORIAL DE VENTAS ---\n";

            for (const auto& venta : historialVentas["ventas"]) {
                std::cout << "\nID: " << venta.value("id", "Sin ID") << "\n";
                std::cout << "Fecha: " << venta.value("fecha", "Sin fecha") << "\n";
                std::cout << "Empleado: " << venta.value("empleado", "Sin empleado") << "\n";
                std::cout << "Metodo de pago: " << venta.value("metodo_pago", "Desconocido") << "\n";
                std::cout << "Subtotal: $" << venta.value("subtotal", 0.0) << "\n";
                std::cout << "Propina: $" << venta.value("propina", 0.0) << "\n";
                std::cout << "Total: $" << venta.value("total", 0.0) << "\n";
                std::cout << "-------------------------------\n"; 
            }

            break;
        }

        default:
        {
            std::cout << "\nOpcion no valida.\n";
            break;
        }
        }
    }

    freeCart(carrito);
    freeProducts(productos);

    return 0;
}

void showMenu(const std::string &rol)
{
    std::cout << "\n--- MALACHIS STORE ---\n";
    std::cout << "-------------------------\n";
    std::cout << "Seleccione una opcion: \n";
    std::cout << "-------------------------\n";
    std::cout << "1. Mostrar catalogo\n";
    std::cout << "2. Agregar producto al carrito\n";
    std::cout << "3. Mostrar carrito\n";
    std::cout << "4. Eliminar producto del carrito\n";
    std::cout << "5. Finalizar compra\n";

    if (rol == "gerente")
    {
        std::cout << "7. Administrar empleados\n";
        std::cout << "8. Administrar inventario\n";
        std::cout << "9. Reportes de ventas\n";
    }

    std::cout << "6. Cerrar sesion\n";
}

bool showInteger(int &value)
{
    std::cin >> value;

    if (std::cin.fail())
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n');

        return false;
    }

    return true;
}
