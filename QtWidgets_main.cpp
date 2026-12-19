#include "QtWidgets_main.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QEvent>
#include <functional>
#include <stdexcept>

QtWidgets_main::QtWidgets_main(QWidget* parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    setWindowTitle("Polynomial Calculator");
    resize(1000, 760);

    QWidget* central = new QWidget;
    setCentralWidget(central);
    QHBoxLayout* root = new QHBoxLayout(central);
    root->setContentsMargins(12, 12, 12, 12);
    root->setSpacing(14);

    // =====================================================
    //  LEFT SIDE : the calculator (displays + keypad)
    // =====================================================
    QWidget* calc = new QWidget;
    calc->setObjectName("calc");
    calc->setFixedWidth(430);
    QVBoxLayout* calcLay = new QVBoxLayout(calc);
    calcLay->setContentsMargins(14, 14, 14, 14);
    calcLay->setSpacing(10);

    // ---- Displays ----
    auto makeDisplay = [this](const QString& text)
        {
            QLineEdit* e = new QLineEdit(text);
            e->setAlignment(Qt::AlignRight);
            e->setProperty("display", true);
            e->setMinimumHeight(46);
            e->installEventFilter(this);
            return e;
        };

    edit1 = makeDisplay("3x^2 - 5x + 2");
    edit2 = makeDisplay("x - 1");
    editX = makeDisplay("2");
    editX->setMinimumHeight(36);

    QLabel* l1 = new QLabel("P1(x)");
    QLabel* l2 = new QLabel("P2(x)");
    QLabel* lx = new QLabel("x =");
    for (QLabel* l : { l1, l2, lx }) l->setProperty("dlabel", true);

    calcLay->addWidget(l1);
    calcLay->addWidget(edit1);
    calcLay->addWidget(l2);
    calcLay->addWidget(edit2);

    QHBoxLayout* xRow = new QHBoxLayout;
    xRow->addWidget(lx);
    xRow->addWidget(editX, 1);
    calcLay->addLayout(xRow);

    active = edit1;
    target = edit1;

    // ---- Button factory ----
    auto makeBtn = [this](const QString& text, const char* kind, std::function<void()> fn)
        {
            QPushButton* b = new QPushButton(text);
            b->setProperty("kind", kind);
            b->setFocusPolicy(Qt::NoFocus);
            b->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            b->setMinimumSize(58, 46);
            connect(b, &QPushButton::clicked, this, [fn]() { fn(); });
            return b;
        };

    auto key = [&](const QString& t, const char* kind = "num")
        {
            return makeBtn(t, kind, [this, t]() { press(t); });
        };

    // ---- Keypad grid ----
    QGridLayout* grid = new QGridLayout;
    grid->setSpacing(8);

    grid->addWidget(makeBtn("C", "clr", [this]() { clearKey(); }), 0, 0);
    grid->addWidget(makeBtn("DEL", "clr", [this]() { backspaceKey(); }), 0, 1);
    grid->addWidget(key("x", "var"), 0, 2);
    grid->addWidget(key("^", "var"), 0, 3);
    grid->addWidget(makeBtn("P1 + P2", "op", [this]() { binaryOp('+'); }), 0, 4);

    grid->addWidget(key("7"), 1, 0);
    grid->addWidget(key("8"), 1, 1);
    grid->addWidget(key("9"), 1, 2);
    grid->addWidget(key(" + ", "var"), 1, 3);
    grid->addWidget(makeBtn("P1 - P2", "op", [this]() { binaryOp('-'); }), 1, 4);

    grid->addWidget(key("4"), 2, 0);
    grid->addWidget(key("5"), 2, 1);
    grid->addWidget(key("6"), 2, 2);
    grid->addWidget(key(" - ", "var"), 2, 3);
    grid->addWidget(makeBtn(QStringLiteral("P1 \u00D7 P2"), "op", [this]() { binaryOp('*'); }), 2, 4);

    grid->addWidget(key("1"), 3, 0);
    grid->addWidget(key("2"), 3, 1);
    grid->addWidget(key("3"), 3, 2);
    grid->addWidget(key(" = ", "var"), 3, 3);
    grid->addWidget(makeBtn(QStringLiteral("P1 \u00F7 P2"), "op", [this]() { binaryOp('/'); }), 3, 4);

    grid->addWidget(key("0"), 4, 0);
    grid->addWidget(key("."), 4, 1);
    grid->addWidget(key("x^2", "var"), 4, 2);
    grid->addWidget(makeBtn("P1<>P2", "clr", [this]() { switchDisplay(); }), 4, 3, 1, 2);

    calcLay->addLayout(grid, 1);

    // ---- Function row ----
    QGridLayout* fn = new QGridLayout;
    fn->setSpacing(8);
    fn->addWidget(makeBtn("d/dx", "fn", [this]() { unaryOp('d'); }), 0, 0);
    fn->addWidget(makeBtn(QStringLiteral("\u222B dx"), "fn", [this]() { unaryOp('i'); }), 0, 1);
    fn->addWidget(makeBtn("Roots", "fn", [this]() { unaryOp('s'); }), 0, 2);
    fn->addWidget(makeBtn("Factor", "fn", [this]() { unaryOp('f'); }), 0, 3);
    fn->addWidget(makeBtn("f(x)", "fn", [this]() { unaryOp('e'); }), 0, 4);
    calcLay->addLayout(fn);

    // ---- Find x row ----
    calcLay->addWidget(makeBtn("Find x  (P1 = P2)", "fn", [this]() { findX(); }));

    root->addWidget(calc);

    // =====================================================
    //  RIGHT SIDE : plain output (like a calculator result)
    // =====================================================
    QVBoxLayout* right = new QVBoxLayout;

    QLabel* title = new QLabel("Result");
    title->setStyleSheet("font-weight: bold; font-size: 14px;");
    right->addWidget(title);

    output = new QPlainTextEdit;
    output->setReadOnly(true);
    output->setStyleSheet(
        "QPlainTextEdit { background: #12131a; color: #f2f2f2;"
        " border: 2px solid #2b2d38; border-radius: 12px; padding: 12px;"
        " font-family: Consolas, monospace; font-size: 20px; }");
    right->addWidget(output, 1);

    root->addLayout(right, 1);

    // =====================================================
    //  Calculator style
    // =====================================================
    calc->setStyleSheet(R"(
        #calc { background: #1e1f26; border-radius: 16px; }

        QLabel[dlabel="true"] { color: #8d93a6; font-size: 12px; font-weight: bold; }

        QLineEdit[display="true"] {
            background: #12131a; color: #f2f2f2;
            border: 2px solid #2b2d38; border-radius: 10px;
            padding: 4px 10px; font-size: 20px;
            font-family: Consolas, monospace;
        }
        QLineEdit[display="true"]:focus { border: 2px solid #ff9f0a; }

        QPushButton { border: none; border-radius: 12px; font-size: 16px; font-weight: bold; }

        QPushButton[kind="num"] { background: #3a3d4a; color: white; }
        QPushButton[kind="num"]:hover { background: #4a4e5e; }

        QPushButton[kind="var"] { background: #2d4a7a; color: white; }
        QPushButton[kind="var"]:hover { background: #3a5f9c; }

        QPushButton[kind="clr"] { background: #a5a8b8; color: #111; }
        QPushButton[kind="clr"]:hover { background: #c2c5d3; }

        QPushButton[kind="op"] { background: #ff9f0a; color: white; }
        QPushButton[kind="op"]:hover { background: #ffb340; }

        QPushButton[kind="fn"] { background: #2f8f5b; color: white; font-size: 14px; }
        QPushButton[kind="fn"]:hover { background: #3cb072; }

        QPushButton:pressed { padding-top: 3px; }
    )");

    showText("Type with the keypad (or the keyboard), e.g.  3x^2 - 5x + 2\n"
        "d/dx, Integral, Roots, Factor and f(x) work on the selected P1 or P2.\n"
        "Find x solves P1 = P2 and shows the values of x.\n"
        "Click a display (P1 / P2 / x) to choose where the keypad types.");
}

QtWidgets_main::~QtWidgets_main() {}

// ================= keypad =================

bool QtWidgets_main::eventFilter(QObject* obj, QEvent* ev)
{
    if (ev->type() == QEvent::FocusIn)
    {
        if (obj == edit1 || obj == edit2 || obj == editX)
            active = static_cast<QLineEdit*>(obj);

        // remember the last polynomial (P1 or P2) the user was on
        if (obj == edit1 || obj == edit2)
            target = static_cast<QLineEdit*>(obj);
    }
    return QMainWindow::eventFilter(obj, ev);
}

void QtWidgets_main::press(const QString& text)
{
    if (!active) active = edit1;
    active->insert(text);
}

void QtWidgets_main::backspaceKey()
{
    if (!active) active = edit1;
    active->backspace();
}

void QtWidgets_main::clearKey()
{
    if (!active) active = edit1;
    active->clear();
}

void QtWidgets_main::switchDisplay()
{
    active = (active == edit1) ? edit2 : edit1;
    target = active;
    active->setFocus();
}

// ================= helpers =================

bool QtWidgets_main::readPoly(QLineEdit* edit, Polynomial& p, const QString& name)
{
    QString text = edit->text().trimmed();
    bool ok = text.contains('=') ? p.setEquation(text.toStdString())
        : p.setExpression(text.toStdString());
    if (!ok)
    {
        showText("Invalid input in " + name + ".\nExample: 3x^2 - 5x + 2");
        return false;
    }
    return true;
}

void QtWidgets_main::showText(const QString& text)
{
    output->setPlainText(text);
}

// ================= operations =================

void QtWidgets_main::binaryOp(char op)
{
    Polynomial a, b;
    if (!readPoly(edit1, a, "P1") || !readPoly(edit2, b, "P2")) return;

    try
    {
        if (op == '/')
        {
            auto qr = a.divide(b);
            showText("Quotient  = " + QString::fromStdString(qr.first.toString()) +
                "\nRemainder = " + QString::fromStdString(qr.second.toString()));
            return;
        }

        Polynomial r;
        QString name;
        if (op == '+') { r = a.add(b);      name = "P1 + P2"; }
        else if (op == '-') { r = a.subtract(b); name = "P1 - P2"; }
        else { r = a.multiply(b); name = "P1 * P2"; }

        showText(name + " = " + QString::fromStdString(r.toString()));
    }
    catch (const std::exception& e)
    {
        showText(QString::fromStdString(e.what()));
    }
}

// Works on whichever polynomial (P1 or P2) is selected
void QtWidgets_main::unaryOp(char op)
{
    QLineEdit* src = target ? target : edit1;
    QString name = (src == edit2) ? "P2" : "P1";

    Polynomial p;
    if (!readPoly(src, p, name)) return;

    switch (op)
    {
    case 'd':
    {
        Polynomial r = p.derivative();
        showText(name + "'(x) = " + QString::fromStdString(r.toString()));
        break;
    }
    case 'i':
    {
        Polynomial r = p.integration();
        showText("Integral of " + name + " = " + QString::fromStdString(r.toString()) + " + C");
        break;
    }
    case 'e':
    {
        bool ok = false;
        double x = editX->text().toDouble(&ok);
        if (!ok) { showText("Enter a valid number for x."); return; }
        showText(name + "(" + editX->text() + ") = " +
            QString::fromStdString(formatNumber(p.evaluate(x))));
        break;
    }
    case 's':
        showText("Roots of " + name + ":\n" + QString::fromStdString(p.solveToString()));
        break;
    case 'f':
        showText("Factorizing " + name + ":\n" + QString::fromStdString(p.factorizeToString()));
        break;
    }
}

// Solves P1 = P2  (same as P1 - P2 = 0) and shows the values of x
void QtWidgets_main::findX()
{
    Polynomial a, b;
    if (!readPoly(edit1, a, "P1") || !readPoly(edit2, b, "P2")) return;

    Polynomial diff = a.subtract(b);

    showText("P1 = P2\n" +
        QString::fromStdString(a.toString()) + " = " +
        QString::fromStdString(b.toString()) + "\n\n" +
        QString::fromStdString(diff.solveToString()));
}