#include "ast.h"
#include "lexer.h"
#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Parser de descenso recursivo: una función por regla de la gramática.
//
//   expresion → termino   (('+' | '-') termino)*         menor precedencia
//   termino   → unario    (('*' | '/' | '%') unario)*
//   unario    → '-' unario | potencia
//   potencia  → primario  ('^' unario)?
//   primario  → NUMBER | '(' expresion ')'                mayor precedencia

typedef struct Parser {
  Lexer lexer;
  Token actual;
  int hasError;
  char *error; // dónde escribir el mensaje (memoria de quien llama)
  size_t tamError;
} Parser;

// Prototipos de las reglas que se usan antes de estar definidas.
static Expr *expresion(Parser *parser);
static Expr *unario(Parser *parser);

// se fija que el tipo del token actual sea de ese tipo (no consume)
static int check(Parser *parser, TokenType tipo) {
  return parser->actual.tipo == tipo;
}

// Devuelve el token actual y le pide el siguiente al lexer.
static Token advance(Parser *parser) {
  Token token = parser->actual;
  parser->actual = nextToken(&parser->lexer);
  return token;
}

// Si el token es de ese tipo, lo consume y lo DESCARTA.
// Sirve para tokens que no hace falta guardar, como '('.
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

// Guarda el mensaje de error y levanta la bandera.
// Solo se guarda el PRIMER error: el parser no se detiene, y lo que sigue
// suele fallar en cadena (errores en cascada) con mensajes que confunden.
static void reportError(Parser *parser, const char *errMsg) {
  if (parser->hasError) // evita error en cascada
    return;
  if (isLastToken(parser)) {
    // el lexema de EOF está vacío: "cerca de ''" no diría nada
    snprintf(parser->error, parser->tamError, "%s al final de la entrada",
             errMsg);
  } else {
    snprintf(parser->error, parser->tamError, "%s cerca de '%.*s'", errMsg,
             (int)parser->actual.lexema.count, parser->actual.lexema.data);
  }
  parser->hasError = 1;
}

// El token actual TIENE que ser de ese tipo (por ejemplo, el ')' de un grupo).
static int expectToken(Parser *parser, TokenType tipo, const char *errMsg) {
  if (check(parser, tipo)) {
    advance(parser);
    return 1;
  }
  reportError(parser, errMsg);
  return 0;
}

// Convierte el lexema de un NUMBER a double.
static double convertNumber(Parser *parser, Token token) {
  char buffer[64];
  // >= y no >: el '\0' necesita su propio lugar (máximo 63 caracteres)
  if (token.lexema.count >= sizeof(buffer)) {
    reportError(parser, "Número demasiado largo");
    return 0;
  }
  memcpy(buffer, token.lexema.data, token.lexema.count);
  buffer[token.lexema.count] = '\0'; // justo después del último carácter
  return strtod(buffer, NULL);
}

// ---------------------------------------------------------------------------
// Reglas de la gramática, de mayor a menor precedencia.
// ---------------------------------------------------------------------------

// primario → NUMBER | '(' expresion ')'
// Mayor precedencia. Es la única regla que crea hojas (Literal), y la que
// vuelve a subir al principio de la gramática con '(': eso permite anidar.
static Expr *primary(Parser *parser) {
  if (check(parser, TokenType_Number)) {
    Token token = advance(parser);
    double literal = convertNumber(parser, token);
    return newLiteral(literal);
  }

  if (match(parser, TokenType_OpenParenthesis)) {
    Expr *interno = expresion(parser); // expande a expresion, para recorrer de
                                       // nuevo desde la menor precedencia
    expectToken(parser, TokenType_CloseParenthesis, "Se esperaba ')'");
    // Aunque falte el ')', se devuelve el grupo y no NULL: así el subárbol
    // interno sigue colgado del árbol y parsear lo libera (si no, leak).
    return newGrouping(interno);
  }

  reportError(parser, "Se esperaba un número o paréntesis");
  return NULL;
}

// potencia → primario ('^' unario)?
static Expr *potencia(Parser *parser) {
  Expr *base = primary(parser);
  if (check(parser, TokenType_Caret)) {
    Token operation = advance(parser);
    Expr *exponent =
        unario(parser); // devuelve -, un literal, u otro signo de potencia
    return newBinary(base, operation, exponent);
  }
  return base; // sin '^': se devuelve lo de primario sin tocarlo
}

// unario → '-' unario | potencia
static Expr *unario(Parser *parser) {
  if (check(parser, TokenType_Minus)) {
    Token operation = advance(parser);
    Expr *operand = unario(parser);
    return newUnary(operation, operand);
  }
  return potencia(parser); // no es una negación: se lo deriva al nivel de abajo
}

// termino → unario (('*' | '/' | '%') unario)*
static Expr *term(Parser *parser) {
  Expr *left = unario(parser);
  while (check(parser, TokenType_Star) || check(parser, TokenType_Slash) ||
         check(parser, TokenType_Percent)) {
    Token operation = advance(parser);
    Expr *right = unario(parser);
    left = newBinary(left, operation, right);
  }
  return left;
}

// expresion → termino (('+' | '-') termino)*
static Expr *expresion(Parser *parser) {
  Expr *left = term(parser);
  while (check(parser, TokenType_Plus) || check(parser, TokenType_Minus)) {
    Token operation = advance(parser);
    Expr *right = term(parser);
    left = newBinary(left, operation, right);
  }
  return left;
}

// ---------------------------------------------------------------------------
// Interfaz pública
// ---------------------------------------------------------------------------

Expr *parsear(const char *entrada) {
  char error[512];
  Expr *arbol = parsearConError(entrada, error, sizeof(error));
  if (arbol == NULL)
    fprintf(stderr, "Error: %s\n", error);
  return arbol;
}

Expr *parsearConError(const char *entrada, char *error, size_t tamError) {
  Parser parser = {0};
  parser.error = error;
  parser.tamError = tamError;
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
