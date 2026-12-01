cmake_minimum_required(VERSION 3.16)

project(MALACHIS LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(pos_core
    cpp/src/main.cpp
    cpp/src/products.cpp
    cpp/src/cart.cpp
    cpp/src/payment.cpp
    cpp/src/sales.cpp
    cpp/src/employee.cpp
)

target_include_directories(pos_core PRIVATE
    cpp/include
    C:/msys64/ucrt64/include
)
