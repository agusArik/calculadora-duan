#ifndef LEXER_H
#define LEXER_H

#include <stddef.h> // size_t
#include <string.h>

typedef struct string {
  const char *data;
  size_t count;
} string;

// tokenizador para entrada de símbolos
typedef unsigned int u32;
typedef u32 TokenType;
enum {
  TokenType_Error,
  TokenType_EOF,
  TokenType_Ident,
  TokenType_Number,
  TokenType_Plus,
  TokenType_Minus, // el lexer no distingue resta de negación: lo decide el
                   // parser
  TokenType_Star,
  TokenType_Slash,
  TokenType_Percent,
  TokenType_Caret,
  TokenType_Equals,
  TokenType_OpenParenthesis,
  TokenType_CloseParenthesis,
  TokenType_Comma,
};

typedef struct Token {
  TokenType tipo;
  string lexema;
} Token;

typedef struct Lexer {
  const char *start;
  const char *current;
} Lexer;

Token nextToken(Lexer *lexer);
const char *tokenName(TokenType tipo);

#endif
