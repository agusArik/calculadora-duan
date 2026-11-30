#include "ast.h"
#include <stdio.h>
#include <stdlib.h>

// reserva un nodo y le pone su tipo; la usan todos los constructores
static Expr *allocExpr(ExprKind kind) {
  Expr *expr = malloc(sizeof *expr);
  if (expr == NULL) {
    fprintf(stderr, "sin memoria\n");
    exit(1);
  }
  expr->kind = kind;
  return expr;
}

// equivalente al constructor Binary(Expr left, Token op, Expr right)
Expr *newBinary(Expr *left, Token op, Expr *right) {
  Expr *expr = allocExpr(ExprKind_Binary);
  expr->as.binary.left = left;
  expr->as.binary.op = op;
  expr->as.binary.right = right;
  return expr;
}

// libera el nodo y todo su subárbol
void freeExpr(Expr *expr) {
  if (expr == NULL)
    return;

  switch (expr->kind) {
  case ExprKind_Binary:
    freeExpr(expr->as.binary.left);
    freeExpr(expr->as.binary.right);
    break;
    // case ExprKind_Unary: ...
  }

  free(expr);
}
