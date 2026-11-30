#ifndef AST_H
#define AST_H

#include "lexer.h"

typedef enum {
  ExprKind_Binary,
  // ExprKind_Unary,
  // ExprKind_Literal,
  // ExprKind_Grouping,
  // ...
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
    // struct { ... } unary;
    // struct { ... } literal;
  } as;
};

Expr *newBinary(Expr *left, Token op, Expr *right);
void  freeExpr(Expr *expr);

#endif
