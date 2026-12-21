#include "eval.h"
#include "parser.h"
#include <math.h>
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

    Expr *arbol = parsear(entrada);
    if (arbol != NULL) {
      double valor = eval(arbol);
      printExpr(arbol);
      printf("\n");

      if (isnan(valor))
        fprintf(stderr, "Error: El número no está definido (NAN)\n");
      else if (isinf(valor))
        fprintf(stderr, "Error: División por cero o valor demasiado grande\n");
      else
        fprintf(stdout, "Resultado: %g\n", valor);
    }
    printf("\n");
    freeExpr(arbol);
  }

  return 0;
}
