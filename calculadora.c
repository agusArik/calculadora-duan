#include "lexer.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

int main(void) {
  char entrada[256];

  printf("Calculadora. Ejemplos: 1 + 2 * 3, 6 / 2 + 4\n");
  printf("Ctrl+D o 'salir' para terminar.\n");

  for (;;) {
    printf("> ");
    fflush(stdout);
    if (fgets(entrada, sizeof(entrada), stdin) == NULL)
      break;
    size_t len = strlen(entrada);
    if (len > 0 && entrada[len - 1] == '\n') {
      entrada[len - 1] = '\0';
    }
    if (strcmp(entrada, "salir") == 0)
      break;
    if (entrada[0] == '\0')
      continue;
    Lexer lexer = {.start = entrada, .current = entrada};
    Token token;
    do {
      token = nextToken(&lexer);
      printf("%-12s '%.*s'\n", tokenName(token.tipo), (int)token.lexema.count,
             token.lexema.data);
    } while (token.tipo != TokenType_EOF);
  }

  return 0;
}
