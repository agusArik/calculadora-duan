#include "ast.h"
#include "lexer.h"
#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Parser {
  Lexer lexer;
  Token actual;
  int hasError;
} Parser;

static Expr *expresion(Parser *parser);
static Expr *unario(Parser *parser);

// se fija que el tipo del token actual sea de ese tipo
static int check(Parser *parser, TokenType tipo) {
  return parser->actual.tipo == tipo;
}

// consume el token
static Token advance(Parser *parser) {
  Token token = parser->actual;
  parser->actual = nextToken(&parser->lexer);
  return token;
}

static int match(Parser *parser, TokenType tipo) {
  if (check(parser, tipo)) {
    advance(parser);
    return 1;
  }
  return 0;
}

static int isLastToken(Parser *parser) {
  return parser->actual.tipo == TokenType_EOF;
}

static void reportError(Parser *parser, const char *errMsg) {
  if (parser->hasError) // evita error en cascada
    return;
  if (isLastToken(parser)) {
    fprintf(stderr, "Error: %s al final de la entrada\n", errMsg);
  } else {
    fprintf(stderr, "Error: %s cerca de '%.*s'\n", errMsg,
            (int)parser->actual.lexema.count, parser->actual.lexema.data);
  }
  parser->hasError = 1;
}

static int expectToken(Parser *parser, TokenType tipo, const char *errMsg) {
  if (check(parser, tipo)) {
    advance(parser);
    return 1;
  }
  reportError(parser, errMsg);
  return 0;
}

static double convertNumber(Parser *parser, Token token) {
  char buffer[64];
  if (token.lexema.count >= sizeof(buffer)) {
    reportError(parser, "Número demasiado largo");
    return 0;
  }
  memcpy(buffer, token.lexema.data, token.lexema.count);
  buffer[token.lexema.count] = '\0';
  return strtod(buffer, NULL);
}

// parseamos expresiones primarias, las de mayor precedencia
static Expr *primario(Parser *parser) {
  if (check(parser, TokenType_Number)) {
    Token token = advance(parser);
    double literal = convertNumber(parser, token);
    return newLiteral(literal);
  }

  if (match(parser, TokenType_OpenParenthesis)) {
    // expandimos a una expresion de parentesis
    Expr *interno = expresion(parser);
    expectToken(parser, TokenType_CloseParenthesis, "Se esperaba ')'");
    return newGrouping(interno);
  }

  reportError(parser, "Se esperaba un número o paréntesis");
  return NULL;
}

static Expr *potencia(Parser *parser) {
  Expr *base = primario(parser);
  if (check(parser, TokenType_Caret)) {
    Token operation = advance(parser);
    Expr *exponent =
        unario(parser); // devuelve -, un literal, u otro signo de potencia
    return newBinary(base, operation, exponent);
  }
  return base;
}

static Expr *unario(Parser *parser) {
  if (check(parser, TokenType_Minus)) {
    Token operation = advance(parser);
    Expr *operand = unario(parser);
    return newUnary(operation, operand);
  }
  return potencia(parser);
}

static Expr *term(Parser *parser) {
  Expr *left = unario(parser);
  while (check(parser, TokenType_Star) || check(parser, TokenType_Slash) ||
         check(parser, TokenType_Percent)) {
    Token operation = advance(parser);
    Expr *right = unario(parser);
    return newBinary(left, operation, right);
  }
  return left;
}

static Expr *expresion(Parser *parser) {
  Expr *left = term(parser);
  while (check(parser, TokenType_Plus) || check(parser, TokenType_Minus)) {
    Token operation = advance(parser);
    Expr *right = unario(parser);
    return newBinary(left, operation, right);
  }
  return left;
}

Expr *parsear(const char *entrada) {
  Parser parser = {0};
  parser.lexer.start = entrada;
  parser.lexer.current = entrada;

  parser.actual = nextToken(&parser.lexer);

  Expr *arbol = expresion(&parser);

  if (!isLastToken(&parser)) {
    reportError(&parser, "Token inesperado");
  }

  if (parser.hasError) {
    freeExpr(arbol);
    return NULL;
  }
  return arbol;
}
