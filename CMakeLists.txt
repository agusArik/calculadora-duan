cmake_minimum_required(VERSION 3.16)
project(calculadora LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
  add_compile_options(/W4 /utf-8)
else()
  add_compile_options(-Wall -Wextra)
endif()

# Lexer, parser, AST y evaluador: los comparten la terminal y la ventana.
add_library(nucleo STATIC lexer.c ast.c parser.c eval.c)
target_include_directories(nucleo PUBLIC ${CMAKE_SOURCE_DIR})
if(UNIX)
  target_link_libraries(nucleo PUBLIC m)
endif()

# Versión de terminal
add_executable(calculadora calculadora.c)
target_link_libraries(calculadora PRIVATE nucleo)

# Versión gráfica
find_package(Qt6 REQUIRED COMPONENTS Widgets)
add_executable(calculadora-qt gui/main.cpp gui/ventana.cpp gui/ventana.h)
target_link_libraries(calculadora-qt PRIVATE nucleo Qt6::Widgets)
# En Windows, que no abra una consola detrás de la ventana.
set_target_properties(calculadora-qt PROPERTIES WIN32_EXECUTABLE ON)
