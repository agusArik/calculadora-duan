#ifndef AST_H
#define AST_H

#include "lexer.h"

typedef enum {
  ExprKind_Binary,
  ExprKind_Unary,
  ExprKind_Literal,
  ExprKind_Grouping,
} ExprKind;

typedef struct Expr Expr;   // declaración adelantada: Expr se usa a sí mismo

struct Expr {
  ExprKind kind;
  union {
    struct {
      Expr *left;
      Token op;
      Expr *right;
    } binary;

    struct {
        Token op;
        Expr *operand;
    } unary;

    struct {
        double value;
    } literal;

    struct {
        Expr *expresion;
    } grouping;
  } as;
};

Expr *newBinary(Expr *left, Token op, Expr *right);
Expr *newUnary(Token op, Expr *operand);
Expr *newLiteral(double value);
Expr *newGrouping(Expr *expresion);
void printExpr(Expr *expr);
void  freeExpr(Expr *expr);

#endif
