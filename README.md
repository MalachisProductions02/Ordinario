# MALACHIS STORE

Sistema de puntos de venta para una tienda de videojuegos.

Proyecto académico con el objetivo de aplicar lo aprendido en este Primer Semestre de Igeniería en Desarrollo de Software y Tecnología utilizando una arquitectura siendo el núcleo de lógica de negocio C++, utilizando un servidor web con Python (Flask) y una interfaz construida con HTML, CSS y JavaScript.

El objetivo es desarrollar un sistema modular que permita administrar un catálogo de videojuegos, procesar ventas y gestionar las operaciones de una tienda.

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

### En desarrollo
- [ ] Interfaz web.
- [ ] Despliegue en línea.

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
