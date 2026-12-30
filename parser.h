#ifndef PARSER_H
#define PARSER_H

#include "ast.h"

// Devuelve el árbol, o NULL si hay un error (y lo imprime en stderr).
Expr *parsear(const char *entrada);

// Igual que parsear, pero no imprime: copia el mensaje de error en `error`.
// La usa la interfaz gráfica, que lo muestra en la ventana.
Expr *parsearConError(const char *entrada, char *error, size_t tamError);

#endif
