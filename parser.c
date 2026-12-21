#include "ast.h"
#include "parser.h"
#include <stdio.h>

typedef struct Parser {
  Lexer lexer;
  Token actual;
  int hasError;
} Parser;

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

static Expr *primario(Parser *parser) {
  if (check(parser, TokenType_Number)) {
    advance(parser);
    double valor = parser->actual.lexema.data;
    return newLiteral(valor);
  }

  if match (parser, )
}

// Expr *parsear(const char *entrada) {}
