#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_QtWidgets_main.h"
#include "poly_calculator.h"

class QLineEdit;
class QPlainTextEdit;

class QtWidgets_main : public QMainWindow
{
    Q_OBJECT

public:
    QtWidgets_main(QWidget* parent = nullptr);
    ~QtWidgets_main();

protected:
    bool eventFilter(QObject* obj, QEvent* ev) override;

private:
    // helpers
    bool readPoly(QLineEdit* edit, Polynomial& p, const QString& name);
    void showText(const QString& text);

    // calculator keypad
    void press(const QString& text);
    void backspaceKey();
    void clearKey();
    void switchDisplay();

    // operations
    void binaryOp(char op);   // + - * /
    void unaryOp(char op);    // d, i, e, s, f  (on the selected polynomial)
    void findX();             // solves P1 = P2 for x

    Ui::QtWidgets_mainClass ui;

    QLineEdit* edit1 = nullptr;
    QLineEdit* edit2 = nullptr;
    QLineEdit* editX = nullptr;
    QLineEdit* active = nullptr;   // the display the keypad types into
    QLineEdit* target = nullptr;   // the polynomial (P1 or P2) the functions work on
    QPlainTextEdit* output = nullptr;
};