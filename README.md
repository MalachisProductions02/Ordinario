# MALACHIS STORE

![Nazuna23](https://cdn.phototourl.com/anon/2026-12-03-e98b9a7e-594f-4a7f-9292-215ad1ef0b11.jpg)

**Sistema de punto de venta para una tienda de videojuegos.**

## Descripción del proyecto

MALACHIS STORE es un proyecto académico desarrollado con el objetivo de aplicar los conocimientos adquiridos durante el primer semestre de Ingeniería en Desarrollo de Software y Tecnología, mediante la construcción de un sistema de punto de venta funcional, modular y estructurado.

El proyecto está diseñado para administrar las operaciones principales de una tienda de videojuegos, permitiendo gestionar un catálogo de productos, controlar existencias, procesar compras, administrar empleados y generar registros de las ventas realizadas.

El núcleo del sistema está desarrollado en **C++**, lenguaje encargado de ejecutar la lógica de negocio y coordinar las operaciones fundamentales del punto de venta. Para la persistencia de información se utilizan archivos **JSON**, que permiten almacenar y recuperar los datos necesarios sin depender de un sistema gestor de bases de datos externo.

A diferencia de una implementación tradicional que concentra todas las operaciones en un único archivo, MALACHIS STORE utiliza una **arquitectura modular**, distribuyendo las responsabilidades del programa en diferentes componentes. Esta organización permite mantener una separación entre las operaciones del catálogo, carrito de compras, procesamiento de pagos, administración de empleados y registro de ventas.

## Funcionamiento general

El sistema sigue un flujo de operación que reproduce las actividades esenciales de un punto de venta:

1. **Autenticación de empleados:** al iniciar el programa, se solicita un identificador y una contraseña. Las credenciales se verifican mediante los registros almacenados en `empleados.json`.
2. **Control de acceso:** una vez autenticado, el sistema identifica el rol del empleado y determina las operaciones administrativas a las que puede acceder.
3. **Administración del catálogo:** los productos se cargan desde archivos JSON y pueden consultarse mediante su identificador. Cada producto contiene información como nombre, precio y existencias.
4. **Gestión del carrito:** permite agregar productos, modificar las cantidades mediante las operaciones disponibles, eliminar elementos y calcular los importes correspondientes.
5. **Procesamiento de pagos:** contempla pagos simulados en efectivo y tarjeta, incluyendo validaciones de saldo y cálculo de propinas.
6. **Registro de ventas:** al completar una compra, se genera un registro con la información de la operación, los productos vendidos, el método de pago y los importes correspondientes.
7. **Generación de tickets:** cada venta genera un comprobante de texto que conserva los detalles de la transacción.
8. **Administración y reportes:** los empleados con permisos de gerente pueden gestionar otros empleados, modificar precios, reabastecer inventario y consultar reportes del historial de ventas.

![Nazuna56](https://cdn.phototourl.com/anon/2026-12-03-611aa055-6544-44bf-be46-4a0b637435c6.jpg)

## Arquitectura y organización del código

La lógica del sistema se encuentra separada en módulos independientes, cada uno con una responsabilidad específica. Los archivos de encabezado (`.h`) declaran las estructuras y funciones disponibles, mientras que los archivos de implementación (`.cpp`) contienen el desarrollo de sus operaciones.

### Módulos principales de C++

| Módulo | Responsabilidad |
| --- | --- |
| `main.cpp` | Punto de entrada del programa. Coordina el flujo de ejecución, autenticación, menús y comunicación entre los módulos. |
| `products.cpp` | Carga, consulta y almacenamiento del catálogo de productos. También permite localizar productos mediante su ID. |
| `cart.cpp` | Gestiona el carrito de compras, las cantidades de productos y el cálculo de subtotales y totales. |
| `payment.cpp` | Procesa los pagos simulados, valida las operaciones bancarias y calcula las propinas y el cambio. |
| `sales.cpp` | Registra las ventas realizadas, actualiza el historial y genera los tickets correspondientes. |
| `employees.cpp` | Gestiona la autenticación, los registros de empleados y las operaciones administrativas relacionadas con ellos. |

### Persistencia de información

![Nazuna34](https://cdn.phototourl.com/anon/2026-12-03-a942a8f6-03f6-4d21-b701-d6100c7696ad.jpg)

MALACHIS STORE utiliza archivos JSON como mecanismo de almacenamiento local. Cada archivo mantiene una categoría específica de información:

| Archivo | Información almacenada |
| --- | --- |
| `productos.json` | Catálogo de videojuegos, precios y existencias. |
| `empleados.json` | Identificadores, credenciales y roles de los empleados. |
| `banco.json` | Tarjetas virtuales y saldos utilizados para simular pagos bancarios. |
| `historial_ventas.json` | Registro histórico de las transacciones realizadas. |

La biblioteca `nlohmann/json` permite que C++ interprete, consulte y modifique estos archivos mediante estructuras JSON, facilitando la persistencia de los datos entre distintas ejecuciones del programa.

### Separación de responsabilidades

La arquitectura modular evita que todas las operaciones dependan directamente de `main.cpp`. En su lugar, el archivo principal actúa como coordinador y utiliza las funciones declaradas en los distintos módulos.

Esta separación permite modificar o ampliar una funcionalidad sin tener que alterar innecesariamente el resto del sistema. Por ejemplo, las operaciones de pago se encuentran aisladas de la administración del catálogo, mientras que el registro de ventas tiene su propio módulo para conservar la información de las transacciones.

El resultado es una estructura más organizada, reutilizable y mantenible, que facilita tanto el desarrollo como la detección y corrección de errores.

## Objetivo académico

Además de desarrollar un sistema funcional, MALACHIS STORE busca poner en práctica conceptos fundamentales de programación y desarrollo de software, entre ellos:

- Programación modular y separación de responsabilidades.
- Programación estructurada en C++.
- Uso de estructuras, funciones y manejo de memoria.
- Lectura, escritura y manipulación de archivos JSON.
- Validación de datos y manejo de errores.
- Implementación de operaciones CRUD.
- Manejo de inventarios y procesamiento de transacciones.
- Organización de proyectos mediante CMake y Ninja.

El proyecto representa una aplicación práctica de los conocimientos del primer semestre, integrando diferentes conceptos en un mismo sistema y priorizando una arquitectura que permita su mantenimiento y crecimiento futuro.

---

![Nazuna](https://cdn.phototourl.com/anon/2026-11-29-d6acdc5f-c3a2-47a1-a80a-f5e9eac15249.jpg)

## Control de Versiones

### Ya construido
- [x] Lectura del catálogo desde archivos JSON.
- [x] Visualización de productos disponibles.
- [x] Búsqueda de videojuegos mediante su ID.
- [x] Actualización del inventario.
- [x] Guardado de cambios en archivos JSON.
- [x] Carrito de compras.
- [x] Procesamiento de pagos simulados.
- [x] Acceso a un banco virtual que almacena tarjetas virtuales.
- [x] Cálculo de subtotales y totales.
- [x] Generación de tickets.
- [x] Historial y reportes de ventas.
- [x] Sistema de inicio de sesión.
- [x] Gestión de empleados y roles.
- [x] Panel de administración.

### Descartado
- ~~Interfaz web~~.
- ~~Despliegue en línea~~.

---

![Nazuna1](https://cdn.phototourl.com/anon/2026-11-29-c3993047-e360-4d65-b080-f67f0ed29a2f.jpg)

## Tecnologías

| Tecnología | Uso |
| --- | --- |
| C++ | Lógica principal del sistema |
| Python | Servidor y comunicación con el núcleo |
| Flask | Aplicación Web |
| HTML5 / CSS | Estructura y diseño |
| JavaScript | Interactividad |
| JSON | Almacenamiento de datos |
| CMake | Gestión de compilación |
| Ninja | Sistema de construcción |
| nlohmann/json | Manipulación de archivos JSON |

---

![Nazuna2](https://cdn.phototourl.com/anon/2026-11-29-49a331ef-a803-4116-b28a-f55eca6afc8d.jpg)

## Estructura del Proyecto

```text
Ordinario/
|
├── backend/
|   ├── routes/
|   └── services/
|
├── cpp/
|   ├── include/
|   |       ├── products.h
|   |       ├── cart.h
|   |       ├── payment.h
|   |       ├── employees.h
|   |       └── sales.h
|   └── src/
|       ├── main.cpp
|       ├── cart.cpp
|       ├── payment.cpp
|       ├── prueba.cpp
|       ├── sales.cpp
|       ├── employee.cpp
|       └── products.cpp
|
├── data/
|   ├── productos.json
|   ├── empleados.json
|   ├── banco.json
|   └── historial_ventas.json
|
├── frontend/
|   ├── static/
|   |   ├── assets/
|   |   ├── css/
|   |   └── js/
|   └── templates/
|
|
├── tests/
|
├── tickets/
|   ├── VENTA_1796102716741.txt
|   ├── VENTA_1796105598521.txt
|   └── VENTA_17961078809510.txt
|
├── CMakeLists.txt
└── README.md

```

> *La estructura representa la organización prevista del proyecto; algunos módulos yy archivos todavía están en desarrollo.*

---
![Nazunaaaa](https://cdn.phototourl.com/anon/2026-12-01-022810e9-e831-43ff-b38e-54733c2c61f4.jpg)

## Instalación de dependencias (Requirements)

Antes de ejecutar MALACHIS STORE, es necesario contar con las herramientas y dependencias necesarias para compilar el núcleo en C++ y ejecutar el servidor web desarrollado en Python.

### 1. Requisitos Previos
- Python 3.12 o superior.
- C++ 17 compatible
- CMake para la configuración del proyecto.
- Ninja como sistema de configuración.
- MSYS2 UCRT64 / GCC para compilar el código C++.
- Git (opcional, para clonar y administrar el repositorio).

### 2. Instalar dependencias de Python

Verificar que Python esté instalado:
```py -3.12 --version```

Instalar Flask
```py -3.12 -m pip install flask```

Verificamos la instalación
```py -3.12 -m flask --version```

### 3. Dependencias de C++

El proyecto utiliza la biblioteca **nlohmann/json** para leer y escribir archivos JSON.

En MSYS2 UCRT64, instalarla mediante:
```pacman -S mingw-w64-ucrt-x86_64-nlohmann-json```

También se requiere un compilador GCC compatible con C++17, CMake y Ninja.

### 4. Verificar Herramientas

Ejecutar los siguientes comandos en PowerShell
```powershell
g++ --version
cmake --version
ninja --version
git --version
```

### 5. Instalar requirements.txt

En una terminal alojada en la raíz del proyecto ejecuta el siguiente comando:
```pip install -r requirements.txt```

### 6. Compilar el proyecto

Desde la carpeta raíz del proyecto:
```powershell
cmake -S . -B build -G Ninja
cmake --build build
```

Luego:
```.\build\pos_core.exe```

> **Nota**: *Las dependencias de desarrollo son necesarias para compilar y ejecutar el proyecto. Se está desarrollando una alternativa que utilice Flask para hostear el proyecto sin presentar dificultades.


---

![Nazuna3](https://cdn.phototourl.com/anon/2026-11-29-aa08ae1c-ce8a-41d9-816f-9c33d04158f5.jpg)

## Compilación

El núcleo de C++ utiliza CMake y Ninja.

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

para ejecutar el programa desde Windows:

```powershell
.\build\pos_core.exe
```

---

![Nazuna4](https://cdn.phototourl.com/anon/2026-11-29-271b8e2a-5e1c-4760-8ee3-864fa3dd0eda.jpg)

## Interfaz

La interfaz busca una estética minimalista inspirada en las tiendas digitales de videojuegos.

| Color | Código |
| --- | --- |
| Negro | `#000000` |
| Blanco | `#FFFFFF` |
| Cyan | `#40E0D0` |
| Magenta | `#E12885` |

El diseño prioriza la legibilidad, el contraste y una navegación sencilla.

---

![Nazuna5](https://cdn.phototourl.com/anon/2026-11-29-c90fe49b-962f-45ea-b30f-971cbf94898d.jpg)

## Estado del Proyecto

**En desarrollo**

Este proyecto se construye de manera progresiva, implementando y probando cada módulo antes de integrarlo al sistema completo.

---

![Nazuna6](https://cdn.phototourl.com/anon/2026-11-29-6b82207d-f816-4d67-a1fb-25fd9178d065.jpg)

## Autoría

Desarrollado por el equipo **MALACHIS**.

*Proyecto que para la prueba del Ordinario de Primer Semestre de la carrera de Ingeniería en Desarrollo de Software y Tecnología.*

---

> "Primero haz que exista, luego desarrollas mejor la idea."

**MALACHIS PRODUCTIONS © 2026**
