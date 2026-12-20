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

void printExpr(Expr *expr) {
  if (expr == NULL) {
    printf("(vacío)");
    return;
  }

  switch (expr->kind) {
  case ExprKind_Binary:
    printf("(%.*s ", (int)expr->as.binary.op.lexema.count,
           expr->as.binary.op.lexema.data);
    printExpr(expr->as.binary.left);
    printf(" ");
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

// libera el nodo y todo su subárbol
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
    break;
  case ExprKind_Grouping:
    freeExpr(expr->as.grouping.expresion);
    break;
  }

  free(expr);
}
