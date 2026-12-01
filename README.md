# Calculadora en C

Calculadora de línea de comandos escrita en C. Lee una expresión, la convierte
en un árbol (AST), muestra el árbol y calcula el resultado.

```
> 1 + 2 * 3
+
├── 1
└── *
    ├── 2
    └── 3
= 7
```

## Requisitos

- `gcc` (o cualquier compilador de C11)
- `make`

En Debian/Ubuntu:

```bash
sudo apt install build-essential
```

En macOS, con las herramientas de línea de comandos de Xcode:

```bash
xcode-select --install
```

## Compilar

Desde la carpeta del proyecto:

```bash
make
```

Esto genera el ejecutable `calculadora`.

### Qué hace `make`

El `Makefile` compila cada archivo `.c` por separado en un archivo objeto
(`.o`) y después los une en un solo ejecutable:

```
calculadora.c ─┐
lexer.c       ─┤
ast.c         ─┼─>  *.o  ─>  calculadora
parser.c      ─┤
evaluador.c   ─┘
```

Es equivalente a correr a mano:

```bash
gcc -std=c11 -Wall -Wextra -g -D_DEFAULT_SOURCE -c calculadora.c lexer.c ast.c parser.c evaluador.c
gcc -o calculadora calculadora.o lexer.o ast.o parser.o evaluador.o -lm
```

Las opciones usadas:

| Opción | Para qué sirve |
|---|---|
| `-std=c11` | Usa el estándar C11 (necesario para las `union` anónimas de `ast.h`) |
| `-Wall -Wextra` | Muestra advertencias sobre código sospechoso |
| `-g` | Agrega información de depuración (para `gdb` o `valgrind`) |
| `-D_DEFAULT_SOURCE` | Habilita constantes como `M_PI` y `M_E` de `math.h` |
| `-c` | Compila sin enlazar: genera solo el `.o` |
| `-lm` | Enlaza la biblioteca matemática (`sin`, `sqrt`, `pow`, ...) |

`make` solo recompila los archivos que cambiaron desde la última vez. Si se
modifica un header (`.h`), recompila todos los `.c`.

## Ejecutar

```bash
./calculadora
```

Escribí una expresión y apretá Enter. Para salir, escribí `salir` o apretá
`Ctrl+D`.

## Limpiar

Borra el ejecutable y los archivos `.o`:

```bash
make clean
```

Conviene hacerlo antes de cambiar de rama con `git checkout`, para no dejar
archivos compilados de otra rama en la carpeta.

## Qué se puede escribir

| Ejemplo | Resultado |
|---|---|
| `1 + 2 * 3` | `7` (la multiplicación va primero) |
| `(1 + 2) * 3` | `9` |
| `10 % 3` | `1` (resto de la división) |
| `2 ^ 10` | `1024` (potencia) |
| `-2 ^ 2` | `-4` (la potencia va antes que el signo) |
| `x = 5` | Guarda `5` en la variable `x` |
| `x * 2` | `10` |
| `sqrt(16) + pi` | `7.14159` |
| `max(3, 7)` | `7` |

- **Operadores:** `+ - * / % ^` y paréntesis.
- **Constantes:** `pi`, `e`.
- **Funciones de 1 argumento:** `sin`, `cos`, `tan`, `sqrt`, `abs`, `log`,
  `exp`, `floor`, `ceil`.
- **Funciones de 2 argumentos:** `max`, `min`, `pow`.

## Archivos

| Archivo | Qué contiene |
|---|---|
| `lexer.h` / `lexer.c` | Separa el texto en tokens (números, operadores, nombres) |
| `ast.h` / `ast.c` | Los nodos del árbol, cómo crearlos, liberarlos e imprimirlos |
| `parser.h` / `parser.c` | Arma el árbol a partir de los tokens, respetando la precedencia |
| `evaluador.h` / `evaluador.c` | Recorre el árbol y calcula el resultado |
| `calculadora.c` | `main`: el bucle que lee expresiones y muestra los resultados |
| `Makefile` | Instrucciones de compilación para `make` |
