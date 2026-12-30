#include "lexer.h"
#include <ctype.h>

// mira el carácter actual sin consumirlo
static char peek(Lexer *lexer) { return *lexer->current; }

// devuelve el carácter actual y avanza al siguiente
static char advance(Lexer *lexer) {
  char c = *lexer->current;
  lexer->current++; // aritmética de punteros: en char * avanza un carácter
  return c;
}

static int isAtEnd(Lexer *lexer) { return *lexer->current == '\0'; }

// Las funciones de ctype.h exigen un valor de unsigned char: con un char
// negativo (cualquier byte de 'ñ' o '×' en UTF-8) el resultado es indefinido.
static int esEspacio(char c) { return isspace((unsigned char)c); }
static int esDigito(char c) { return isdigit((unsigned char)c); }
static int esLetra(char c) { return isalpha((unsigned char)c); }
static int esAlfanumerico(char c) { return isalnum((unsigned char)c); }

// Arma el token con el texto entre start y current.
static Token addToken(Lexer *lexer, TokenType tipo) {
  Token token;
  token.tipo = tipo;
  token.lexema.data = lexer->start;
  token.lexema.count = (size_t)(lexer->current - lexer->start);
  return token;
}

// Es un autómata finito determinista: cada while es un estado que se repite.
// No hay recursión porque la gramática léxica no anida (un número nunca
// contiene otro número).
Token nextToken(Lexer *lexer) {
  while (!isAtEnd(lexer) && esEspacio(peek(lexer))) {
    advance(lexer);
  }
  lexer->start = lexer->current;

  if (isAtEnd(lexer)) {
    return addToken(lexer, TokenType_EOF);
  }

  char c = advance(lexer);

  if (esDigito(c)) {
    while (!isAtEnd(lexer) && esDigito(peek(lexer))) {
      advance(lexer);
    }
    if (!isAtEnd(lexer) && peek(lexer) == '.') {
      advance(lexer);
      while (!isAtEnd(lexer) && esDigito(peek(lexer))) {
        advance(lexer);
      }
    }
    return addToken(lexer, TokenType_Number);
  }

  // IDENT = LETRA ( LETRA | DIGITO )*
  if (esLetra(c) || c == '_') {
    while (!isAtEnd(lexer) && (esAlfanumerico(peek(lexer)) || peek(lexer) == '_')) {
      advance(lexer);
    }
    return addToken(lexer, TokenType_Ident);
  }

  switch (c) {
  case '+':
    return addToken(lexer, TokenType_Plus);
  case '-':
    return addToken(lexer, TokenType_Minus);
  case '*':
    return addToken(lexer, TokenType_Star);
  case '/':
    return addToken(lexer, TokenType_Slash);
  case '%':
    return addToken(lexer, TokenType_Percent);
  case '^':
    return addToken(lexer, TokenType_Caret);
  case '=':
    return addToken(lexer, TokenType_Equals);
  case '(':
    return addToken(lexer, TokenType_OpenParenthesis);
  case ')':
    return addToken(lexer, TokenType_CloseParenthesis);
  case ',':
    return addToken(lexer, TokenType_Comma);
  }

  // En UTF-8 un carácter como '×' ocupa varios bytes, y los de continuación
  // empiezan con los bits 10. Se consumen todos para que el mensaje de error
  // muestre el carácter entero.
  while (((unsigned char)peek(lexer) & 0xC0) == 0x80) {
    advance(lexer);
  }
  return addToken(lexer, TokenType_Error);
}

const char *tokenName(TokenType tipo) {
  switch (tipo) {
  case TokenType_Error:
    return "ERROR";
  case TokenType_EOF:
    return "EOF";
  case TokenType_Ident:
    return "IDENT";
  case TokenType_Number:
    return "NUMBER";
  case TokenType_Plus:
    return "PLUS";
  case TokenType_Minus:
    return "MINUS";
  case TokenType_Star:
    return "STAR";
  case TokenType_Slash:
    return "SLASH";
  case TokenType_Percent:
    return "PERCENT";
  case TokenType_Caret:
    return "CARET";
  case TokenType_Equals:
    return "EQUALS";
  case TokenType_OpenParenthesis:
    return "OPEN_PAREN";
  case TokenType_CloseParenthesis:
    return "CLOSE_PAREN";
  case TokenType_Comma:
    return "COMMA";
  default:
    return "UNKNOWN";
  }
}
