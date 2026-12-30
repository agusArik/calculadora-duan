#include "ventana.h"
#include <QApplication>
#include <clocale>

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  // QApplication activa el idioma del sistema. En español el separador decimal
  // es la coma, y strtod (en parser.c) leería "3.5" como 3. Tiene que ir
  // DESPUÉS de crear app.
  std::setlocale(LC_NUMERIC, "C");

  Ventana ventana;
  ventana.show();
  return app.exec();
}
