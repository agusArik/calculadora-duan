#include "ast.h"
#include <stdio.h>
#include <stdlib.h>

// Reserva un nodo y le pone su tipo; la usan todos los constructores.
static Expr *allocExpr(ExprKind kind) {
  Expr *expr = malloc(sizeof *expr); // sizeof *expr: no se desincroniza si
                                     // cambia el tipo del puntero
  if (expr == NULL) {
    fprintf(stderr, "sin memoria\n");
    exit(1);
  }

  expr->kind = kind;
  return expr;
}

// equivalente al constructor Binary(Expr left, Token op, Expr right)
// decir expr es como decir que tenemos un nodo de un arbol
Expr *newBinary(Expr *left, Token op, Expr *right) {
  Expr *expr = allocExpr(ExprKind_Binary);
  expr->as.binary.left = left;
  expr->as.binary.op = op;
  expr->as.binary.right = right;
  return expr;
}

Expr *newUnary(Token op, Expr *operand) {
  Expr *expr = allocExpr(ExprKind_Unary);
  expr->as.unary.op = op;
  expr->as.unary.operand = operand;
  return expr;
}

Expr *newLiteral(double value) {
  Expr *expr = allocExpr(ExprKind_Literal);
  expr->as.literal.value = value;
  return expr;
}

Expr *newGrouping(Expr *expresion) {
  Expr *expr = allocExpr(ExprKind_Grouping);
  expr->as.grouping.expresion = expresion;
  return expr;
}

// Notación prefija: cada nodo con hijos se imprime como (nombre hijos...),
void printExpr(Expr *expr) {
  if (expr == NULL) { // puede pasar en un árbol armado a medias por un error
    printf("(vacío)");
    return;
  }

  switch (expr->kind) {
  case ExprKind_Binary:
    // El lexema no termina en '\0': %.*s imprime exactamente count caracteres.
    printf("(%.*s ", (int)expr->as.binary.op.lexema.count,
           expr->as.binary.op.lexema.data);
    printExpr(expr->as.binary.left);
    printf(" "); // el separador entre hijos lo imprime el padre
    printExpr(expr->as.binary.right);
    printf(")");
    break;
  case ExprKind_Unary:
    printf("(%.*s ", (int)expr->as.unary.op.lexema.count,
           expr->as.unary.op.lexema.data);
    printExpr(expr->as.unary.operand);
    printf(")");
    break;
  case ExprKind_Literal:
    printf("%g", expr->as.literal.value);
    break;
  case ExprKind_Grouping:
    printf("(group ");
    printExpr(expr->as.grouping.expresion);
    printf(")");
    break;
  }
}

// Recorrido en POSTORDEN: primero los hijos, después el nodo.
void freeExpr(Expr *expr) {
  if (expr == NULL)
    return;

  switch (expr->kind) {
  case ExprKind_Binary:
    freeExpr(expr->as.binary.left);
    freeExpr(expr->as.binary.right);
    break;
  case ExprKind_Unary:
    freeExpr(expr->as.unary.operand);
    break;
  case ExprKind_Literal:
    break; // sin hijos, pero el case queda explícito (y evita el warning)
  case ExprKind_Grouping:
    freeExpr(expr->as.grouping.expresion);
    break;
  }

  free(expr);
}
