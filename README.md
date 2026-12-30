# Calculadora en C

Calculadora de expresiones aritméticas en C, de línea de comandos. Tiene un lexer escrito a mano, un parser de descenso recursivo que construye un árbol de sintaxis abstracta (AST) y un evaluador que recorre ese árbol.

```
> -(1 + 2) * 3.5
(* (- (group (+ 1 2))) 3.5)
Resultado: -10.5
```

## Qué soporta

| Elemento | Ejemplo | Notas |
|---|---|---|
| Números | `3`, `3.14`, `3.` | Decimales con punto |
| Suma y resta | `1 + 2 - 3` | Asociativas a izquierda |
| Multiplicación, división, resto | `6 * 2 / 4 % 3` | `%` usa `fmod`: funciona con decimales |
| Potencia | `2 ^ 3 ^ 2` = 512 | Asociativa a derecha |
| Menos unario | `-2`, `--2`, `2 ^ -1` | `-2 ^ 2` = -4 (convención matemática) |
| Paréntesis | `(1 + 2) * 3` | Se pueden anidar |

### Precedencia (de menor a mayor)

| Nivel | Operadores | Asociatividad |
|---|---|---|
| 1 | `+` `-` | Izquierda |
| 2 | `*` `/` `%` | Izquierda |
| 3 | `-` (unario) | Derecha |
| 4 | `^` | Derecha |
| 5 | números, `( )` | — |

### Errores

| Entrada | Mensaje |
|---|---|
| `(1 + 2` | `Error: Se esperaba ')' al final de la entrada` |
| `1 +` | `Error: Se esperaba un número o paréntesis al final de la entrada` |
| `3 4` | `Error: Token inesperado cerca de '4'` |
| `1 / 0`, `10 ^ 400` | `Error: División por cero o valor demasiado grande` |
| `0 / 0`, `(-8) ^ 0.5` | `Error: El número no está definido (NAN)` |

Los errores van a `stderr` y los resultados a `stdout`.

## Estructura

```
.
├── calculadora.c   # main: el REPL (leer línea → parsear → evaluar → imprimir)
├── lexer.h/.c      # caracteres → tokens
├── parser.h/.c     # tokens → árbol (descenso recursivo)
├── ast.h/.c        # nodos del árbol, printExpr y freeExpr
├── eval.h/.c       # árbol → número
├── gui/            # ventana en Qt (C++); usa el mismo lexer, parser, AST y eval
└── CMakeLists.txt  # compila las dos versiones: terminal y ventana
```

```
"-(1 + 2) * 3.5"
      │  lexer
      ▼
MINUS ( NUMBER + NUMBER ) STAR NUMBER EOF
      │  parser
      ▼
(* (- (group (+ 1 2))) 3.5)
      │  evaluador
      ▼
-10.5
```

## Compilar en Linux (o WSL)

Requisitos: `gcc` o `clang` con soporte para C11. En NixOS: `nix-shell -p gcc gdb valgrind`.

```sh
gcc -std=c11 -Wall -Wextra -o calculadora calculadora.c lexer.c ast.c parser.c eval.c -lm
```

| Flag | Para qué sirve |
|---|---|
| `-std=c11` | Compila como C11 estándar |
| `-Wall -Wextra` | Activa los avisos más útiles |
| `-o calculadora` | Nombre del ejecutable |
| `-lm` | Enlaza la biblioteca matemática (`pow`, `fmod`). Va **al final** |

Sin `-lm`, el enlazador falla con `referencia sin definir al símbolo «pow»` y `Falta DSO en la línea de órdenes`: `<math.h>` declara las funciones, pero su código está en `libm`.

### Compilación para depurar

```sh
gcc -std=c11 -Wall -Wextra -g -fsanitize=address,undefined \
    -o calculadora calculadora.c lexer.c ast.c parser.c eval.c -lm
```

| Flag | Para qué sirve |
|---|---|
| `-g` | Información de depuración (para `gdb` y para que los errores muestren líneas) |
| `-fsanitize=address` | Accesos fuera de límites, uso después de `free`, pérdidas de memoria |
| `-fsanitize=undefined` | Comportamiento indefinido |

Como alternativa a los sanitizers (no se usan juntos), compilar sin ellos y correr:

```sh
valgrind --leak-check=full ./calculadora
```

## Compilar en Windows

El código es C estándar: no usa nada propio de Linux, así que **no hace falta una versión aparte**. Hay tres formas de compilarlo:

| Opción | Resultado | Sanitizers |
|---|---|---|
| WSL | Ejecutable de Linux, corre dentro de WSL | Sí (los de gcc) |
| MSYS2 + MinGW-w64 | `calculadora.exe` nativo | No |
| Visual Studio (MSVC) | `calculadora.exe` nativo | AddressSanitizer |

### Opción 1: WSL

En PowerShell como administrador:

```powershell
wsl --install
```

Después, dentro de WSL, seguir las instrucciones de Linux.

### Opción 2: MSYS2 (gcc nativo)

1. Instalar [MSYS2](https://www.msys2.org).
2. En la terminal **MSYS2 UCRT64**, instalar gcc:
   ```sh
   pacman -S mingw-w64-ucrt-x86_64-gcc
   ```
3. Compilar con el mismo comando que en Linux. `-lm` no hace falta en Windows, pero no molesta:
   ```sh
   gcc -std=c11 -Wall -Wextra -o calculadora.exe calculadora.c lexer.c ast.c parser.c eval.c
   ```

### Opción 3: Visual Studio (MSVC)

Desde la **Developer Command Prompt for VS** (Visual Studio 2019 16.8 o posterior):

```bat
cl /std:c11 /W4 /utf-8 /Fe:calculadora.exe calculadora.c lexer.c ast.c parser.c eval.c
```

| Flag | Para qué sirve |
|---|---|
| `/std:c11` | Compila como C11 |
| `/W4` | Nivel alto de avisos (equivalente aproximado a `-Wall -Wextra`) |
| `/utf-8` | Lee el código fuente como UTF-8 (los mensajes tienen tildes) |
| `/Fe:` | Nombre del ejecutable |

En MSVC las funciones matemáticas están en la biblioteca estándar: no hay `-lm`. Para depurar con AddressSanitizer se agregan `/fsanitize=address /Zi`.

### Diferencias al usarla en Windows

- **Fin de la entrada:** `Ctrl+Z` y después `Enter`, en lugar de `Ctrl+D`. `salir` funciona igual.
- **Tildes en los mensajes:** la consola clásica (`cmd`) puede mostrar `NÃºmero` en lugar de `Número`. Se resuelve usando Windows Terminal, o ejecutando `chcp 65001` antes de la calculadora para pasar la consola a UTF-8.
- **Fin de línea:** `fgets` en modo texto convierte `\r\n` en `\n`, así que el código no necesita cambios.

## Ejecutar

```sh
./calculadora              # Linux / WSL / MSYS2
calculadora.exe            # Windows (cmd o PowerShell)
```

Lee una expresión por línea hasta `salir` o fin de archivo. También acepta entrada por tubería:

```sh
echo "2 ^ 10" | ./calculadora
```

## Versión gráfica (Qt)

Una ventana con teclado, resultado y el AST dibujado como árbol. Está escrita en C++ con Qt 6 Widgets y llama a las mismas funciones de C (`parsearConError`, `eval`, `freeExpr`).

Requisitos: CMake 3.16 o posterior, un compilador de C++17 y Qt 6.

| Sistema | Instalar dependencias |
|---|---|
| Debian / Ubuntu / WSL | `sudo apt install build-essential cmake qt6-base-dev` |
| NixOS | `nix-shell -p gcc cmake qt6.qtbase` |
| MSYS2 UCRT64 | `pacman -S mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,qt6-base}` |

Compilar y ejecutar:

```sh
cmake -S . -B build
cmake --build build
./build/calculadora-qt
```

CMake también compila la versión de terminal, en `build/calculadora`. Para compilar solo esa no hace falta Qt: alcanza con el comando de `gcc` de más arriba.

Se puede escribir con el teclado o con los botones; `Enter` o `=` calculan. El separador decimal es siempre el punto.

## Configuración del editor (clangd)

Sin configuración, clangd puede analizar los `.h` como C++ y dar errores falsos. Un archivo `.clangd` en la raíz le indica que el proyecto es C:

```yaml
CompileFlags:
  Add: [-xc, -std=c11, -Wall, -Wextra]
```

Para que clangd use exactamente las flags del build, se puede generar un `compile_commands.json` con `bear -- make` (si hay Makefile).

## Próxima versión

Planeado: factorial (`3!`, operador postfijo) y funciones trigonométricas (`sin(x)`, `cos(x)`, `tan(x)`) como operadores unarios. La calculadora no va a tener variables, asignación ni funciones de varios argumentos.

## Referencias

- Robert Nystrom, *Crafting Interpreters*, capítulos 5 a 7.
- Theodore Norvell, *Parsing Expressions by Recursive Descent*.
