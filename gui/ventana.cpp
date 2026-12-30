#include "ventana.h"
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTreeWidget>
#include <QVBoxLayout>
#include <cmath>

// El núcleo está compilado como C. extern "C" le avisa al compilador de C++
// que busque esas funciones con su nombre de C.
extern "C" {
#include "eval.h"
#include "parser.h"
}

// ---------------------------------------------------------------------------
// Del árbol de C (Expr) al árbol que dibuja Qt (QTreeWidgetItem)
// ---------------------------------------------------------------------------

static QString textoToken(const Token &token) {
  return QString::fromUtf8(token.lexema.data, token.lexema.count);
}

// 12 cifras: alcanza para números grandes y esconde el error de redondeo de
// double (0.1 + 0.2 se ve como 0.3).
static QString textoNumero(double valor) {
  return QString::number(valor, 'g', 12);
}

// Recorre el árbol igual que printExpr, pero crea items en vez de imprimir.
static QTreeWidgetItem *crearItem(const Expr *expr) {
  auto *item = new QTreeWidgetItem;

  switch (expr->kind) {
  case ExprKind_Binary:
    item->setText(0, textoToken(expr->as.binary.op));
    item->addChild(crearItem(expr->as.binary.left));
    item->addChild(crearItem(expr->as.binary.right));
    break;
  case ExprKind_Unary:
    item->setText(0, textoToken(expr->as.unary.op) + " (unario)");
    item->addChild(crearItem(expr->as.unary.operand));
    break;
  case ExprKind_Literal:
    item->setText(0, textoNumero(expr->as.literal.value));
    break;
  case ExprKind_Grouping:
    item->setText(0, "( )");
    item->addChild(crearItem(expr->as.grouping.expresion));
    break;
  }
  return item;
}

// ---------------------------------------------------------------------------
// Ventana
// ---------------------------------------------------------------------------

Ventana::Ventana(QWidget *parent) : QWidget(parent) {
  setWindowTitle("Calculadora");

  entrada = new QLineEdit;
  entrada->setObjectName("entrada");
  entrada->setPlaceholderText("Ejemplo: -(1 + 2) * 3.5");
  entrada->setMaxLength(255); // el mismo límite que la versión de terminal
  QFont fuente = entrada->font();
  fuente.setPointSize(16);
  entrada->setFont(fuente);

  resultado = new QLabel;
  resultado->setObjectName("resultado");
  resultado->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
  resultado->setTextFormat(Qt::PlainText);
  resultado->setTextInteractionFlags(Qt::TextSelectableByMouse);
  resultado->setWordWrap(true);
  // Alto fijo para dos líneas: el teclado no se mueve si el error es largo.
  resultado->setFixedHeight(64);

  arbol = new QTreeWidget;
  arbol->setObjectName("arbol");
  arbol->setHeaderLabel("Árbol de sintaxis (AST)");
  arbol->setMinimumHeight(180);

  auto *columna = new QVBoxLayout(this);
  columna->addWidget(entrada);
  columna->addWidget(resultado);
  columna->addLayout(crearTeclado());
  columna->addWidget(arbol, 1); // el árbol se queda con el espacio que sobra

  connect(entrada, &QLineEdit::returnPressed, this, [this] { calcular(); });
  // Al editar, el resultado anterior ya no corresponde a lo que está escrito.
  connect(entrada, &QLineEdit::textChanged, this,
          [this] { limpiarResultado(); });

  limpiarResultado();
  resize(380, 620);
}

QGridLayout *Ventana::crearTeclado() {
  auto *teclado = new QGridLayout;

  auto agregar = [this, teclado](const QString &texto, int fila, int col,
                                 int ancho, auto accion) {
    auto *boton = new QPushButton(texto);
    boton->setObjectName("boton_" + texto);
    boton->setMinimumHeight(42);
    // Sin foco: el cursor se queda en la entrada al usar los botones.
    boton->setFocusPolicy(Qt::NoFocus);
    connect(boton, &QPushButton::clicked, this, accion);
    teclado->addWidget(boton, fila, col, 1, ancho);
  };

  agregar("Limpiar", 0, 0, 3, [this] { entrada->clear(); });
  agregar("Borrar", 0, 3, 2, [this] { entrada->backspace(); });

  const QStringList filas[] = {
      {"7", "8", "9", "(", ")"},
      {"4", "5", "6", "*", "/"},
      {"1", "2", "3", "+", "-"},
      {"0", ".", "^", "%", "="},
  };
  int fila = 1;
  for (const QStringList &teclas : filas) {
    for (int col = 0; col < teclas.size(); col++) {
      const QString tecla = teclas[col];
      if (tecla == "=")
        agregar(tecla, fila, col, 1, [this] { calcular(); });
      else
        agregar(tecla, fila, col, 1, [this, tecla] { entrada->insert(tecla); });
    }
    fila++;
  }
  return teclado;
}

void Ventana::calcular() {
  limpiarResultado();

  // Los tokens del árbol apuntan dentro de este texto: tiene que seguir vivo
  // hasta después de freeExpr.
  const QByteArray texto = entrada->text().toUtf8();
  if (texto.trimmed().isEmpty())
    return;

  char error[512];
  Expr *expr = parsearConError(texto.constData(), error, sizeof(error));
  if (expr == nullptr) {
    mostrarError(QString::fromUtf8(error));
    return;
  }

  arbol->addTopLevelItem(crearItem(expr));
  arbol->expandAll();
  mostrarResultado(eval(expr));
  freeExpr(expr);
}

void Ventana::limpiarResultado() {
  resultado->clear();
  arbol->clear();
}

void Ventana::mostrarResultado(double valor) {
  if (std::isnan(valor)) {
    mostrarError("El número no está definido (NAN)");
  } else if (std::isinf(valor)) {
    mostrarError("División por cero o valor demasiado grande");
  } else {
    resultado->setStyleSheet("font-size: 22pt; font-weight: bold;");
    resultado->setText("= " + textoNumero(valor));
  }
}

void Ventana::mostrarError(const QString &mensaje) {
  resultado->setStyleSheet("font-size: 11pt; color: #d32f2f;");
  resultado->setText("Error: " + mensaje);
}
