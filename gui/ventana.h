#ifndef VENTANA_H
#define VENTANA_H

#include <QWidget>

class QGridLayout;
class QLabel;
class QLineEdit;
class QTreeWidget;

class Ventana : public QWidget {
public:
  explicit Ventana(QWidget *parent = nullptr);

private:
  QGridLayout *crearTeclado();
  void calcular();
  void limpiarResultado();
  void mostrarResultado(double valor);
  void mostrarError(const QString &mensaje);

  // Qt libera estos widgets: su padre es la ventana.
  QLineEdit *entrada;
  QLabel *resultado;
  QTreeWidget *arbol;
};

#endif
