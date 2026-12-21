#include "ast.h"
#include "eval.h"
#include "lexer.h"
#include <math.h>

double eval(Expr *expr) {
  switch (expr->kind) {
  case ExprKind_Literal:
    return expr->as.literal.value;

  case ExprKind_Binary: {
    double a = eval(expr->as.binary.left);
    double b = eval(expr->as.binary.right);
    switch (expr->as.binary.op.tipo) {
    case TokenType_Plus:
      return a + b;
    case TokenType_Minus:
      return a - b;
    case TokenType_Star:
      return a * b;
    case TokenType_Slash:
      return a / b;
    case TokenType_Percent:
      return fmod(a, b);
    case TokenType_Caret:
      return pow(a, b);
    default:
      return NAN;
    }
  }

  case ExprKind_Unary: {
    double a = eval(expr->as.unary.operand);
    switch (expr->as.unary.op.tipo) {
    case TokenType_Minus:
      return -a;
    default:
      return NAN;
    }
  }

  case ExprKind_Grouping:
    return eval(expr->as.grouping.expresion);
  }
  return 0;
}
