# Polynomial Calculator

A polynomial calculator written in C++ using a **linked-list data structure**, with a graphical interface built using **Qt Widgets**.

## Features

- Addition, subtraction and multiplication of polynomials
- Polynomial long division (quotient and remainder)
- Derivative and integration
- Evaluation of a polynomial at a given value of x
- Finding roots (including complex roots) using the Durand-Kerner method
- Factorization based on the roots
- Solving equations of the form `P1 = P2`
- Saving a polynomial to a file and loading it back
- Calculator-style GUI with a keypad, two polynomial displays (P1, P2) and a result panel

## Data Structures

- **Singly linked list**: each node stores a coefficient and an exponent, and the list is kept sorted by exponent (highest first). Equal exponents are combined and zero terms are removed automatically.
- Dynamic memory allocation with a copy constructor, `operator=` and a destructor to avoid memory leaks.
- `std::vector` for roots and for exporting terms.

## Technologies

- C++
- Qt Framework (Qt Widgets)
- Visual Studio with the Qt VS Tools extension
- Object-Oriented Programming

## Project Structure

| File | Description |
|------|-------------|
| `main.cpp` | Application entry point |
| `poly_calculator.h` / `poly_calculator.cpp` | `Polynomial` class (linked list, arithmetic, calculus, roots, files) |
| `QtWidgets_main.h` / `QtWidgets_main.cpp` | Main window (GUI) |
| `QtWidgets_main.ui` | Qt Designer form |
| `QtWidgets_main.qrc` | Qt resource file |
| `QtWidgets_main.vcxproj` / `.vcxproj.filters` | Visual Studio project files |

## How to Run

1. Install Visual Studio and the **Qt VS Tools** extension, plus a Qt version (for example Qt 6 with the MSVC kit).
2. Clone the repository:
   ```
   git clone https://github.com/USERNAME/Polynomial-Calculator.git
   ```
3. Open `QtWidgets_main.vcxproj` in Visual Studio.
4. Select the Qt version in the Qt VS Tools settings if asked.
5. Build and run the project.

## How to Use

- Type a polynomial using the keypad or the keyboard, for example `3x^2 - 5x + 2`.
- Click a display (P1, P2 or x) to choose where the keypad types.
- Use `P1 + P2`, `P1 - P2`, `P1 × P2` and `P1 ÷ P2` for operations on both polynomials.
- Use `d/dx`, `∫ dx`, `Roots`, `Factor` and `f(x)` on the selected polynomial.
- Use `Find x (P1 = P2)` to solve the equation formed by the two polynomials.

Use Cases
Use Case 1: Checking homework answers

Who: A first-year engineering student.

Problem: The student solved a polynomial long division by hand and is not sure the answer is correct. A normal calculator cannot divide polynomials.

Steps:

Type 3x^2 - 5x + 2 in P1 and x - 1 in P2.
Press P1 ÷ P2.

Result: The calculator shows Quotient = 3x - 2 and Remainder = 0, so the student confirms the answer in seconds.

Use Case 2: Finding roots for an exam question

Who: A science student studying for a calculus exam.

Problem: Finding the roots of x^2 + 4 by hand is confusing because the roots are complex, and there is no easy way to check them.

Steps:

Type x^2 + 4 in P1.
Press Roots to see the roots.
Press Factor to see the factored form.

Result: The student sees the complex roots 2i and -2i and the factored form, and understands why the polynomial has no real roots.

Use Case 3: Preparing a model answer

Who: A teaching assistant who prepares solutions for exercise sheets.

Problem: Checking every derivative, integral, and value by hand takes a long time and mistakes can slip into the model answer.

Steps:

Type x^3 + 2x in P1.
Press d/dx for the derivative, then ∫ dx for the integral.
Type 2 in the x box and press f(x) to get the value at x = 2.

Result: The assistant gets the derivative 3x^2 + 2, the integral 0.25x^4 + x^2 + C, and the value 12 in a few clicks, and can copy them directly into the solution sheet.


</head>
<body>
<h2>Tasks distribution:</h2>
<table>
  <tr>
    <th>ID</th>
    <th>Task name</th>
    <th>Description</th>
    <th>Start date</th>
    <th>End date</th>
    <th>Duration in<br>hours</th>
    <th>Assigned to</th>
  </tr>
  <tr><td class="id">1</td><td>Header &amp; class skeleton</td><td>Create poly_calculator.h with the Node struct, head and the class skeleton</td><td class="date">10/12/2026</td><td class="date">10/12/2026</td><td class="dur" align="center" style="text-align:center">2</td><td>Hana Bakry</td></tr>
  <tr><td class="id">2</td><td>Linked list core</td><td>Constructors, destructor, operator=, clear(), insertTerm() (sorted, merges equal exponents, removes zeros), addTerm(), isZero(), degree()</td><td class="date">10/12/2026</td><td class="date">11/12/2026</td><td class="dur" align="center" style="text-align:center">6</td><td>Hana Bakry</td></tr>
  <tr><td class="id">3</td><td>Number formatting</td><td>formatNumber(), formatComplex() and factorString()</td><td class="date">11/12/2026</td><td class="date">11/12/2026</td><td class="dur" align="center" style="text-align:center">3</td><td>Yassin Mostafa</td></tr>
  <tr><td class="id">4</td><td>Parser &amp; display</td><td>setExpression(), setEquation(), toString() and display() with invalid input handling</td><td class="date">12/12/2026</td><td class="date">13/12/2026</td><td class="dur" align="center" style="text-align:center">7</td><td>Yassin Mostafa</td></tr>
  <tr><td class="id">5</td><td>Polynomial arithmetic</td><td>add(), subtract(), multiply() and divide() (long division, error on zero divisor)</td><td class="date">12/12/2026</td><td class="date">13/12/2026</td><td class="dur" align="center" style="text-align:center">7</td><td>Yassin Khairy</td></tr>
  <tr><td class="id">6</td><td>Root finding</td><td>findRoots() using the Durand-Kerner method (complex roots supported)</td><td class="date">12/12/2026</td><td class="date">14/12/2026</td><td class="dur" align="center" style="text-align:center">8</td><td>Mohammed Sokkar</td></tr>
  <tr><td class="id">7</td><td>File operations</td><td>saveToFile(), loadFromFile() and getTerms()</td><td class="date">13/12/2026</td><td class="date">13/12/2026</td><td class="dur" align="center" style="text-align:center">2</td><td>Ali Mahmoud</td></tr>
  <tr><td class="id">8</td><td>Main window</td><td>QtWidgets_main.h, constructor and destructor (main layout)</td><td class="date">13/12/2026</td><td class="date">14/12/2026</td><td class="dur" align="center" style="text-align:center">4</td><td>Ali Mahmoud</td></tr>
  <tr><td class="id">9</td><td>Calculus &amp; evaluation</td><td>derivative(), integration() and evaluate()</td><td class="date">14/12/2026</td><td class="date">14/12/2026</td><td class="dur" align="center" style="text-align:center">2</td><td>Yassin Khairy</td></tr>
  <tr><td class="id">10</td><td>Solve &amp; factorize</td><td>prepareRoots(), solve(), factorize(), solveToString() and factorizeToString()</td><td class="date">14/12/2026</td><td class="date">15/12/2026</td><td class="dur" align="center" style="text-align:center">5</td><td>Mohammed Sokkar</td></tr>
  <tr><td class="id">11</td><td>Keypad &amp; style</td><td>makeBtn(), key(), buildKeypad() and applyStyle()</td><td class="date">14/12/2026</td><td class="date">15/12/2026</td><td class="dur" align="center" style="text-align:center">6</td><td>Ali Mahmoud</td></tr>
  <tr><td class="id">12</td><td>main.cpp &amp; keypad actions</td><td>main.cpp, eventFilter(), press(), backspaceKey(), clearKey(), switchDisplay()</td><td class="date">14/12/2026</td><td class="date">15/12/2026</td><td class="dur" align="center" style="text-align:center">4</td><td>Hana Bakry</td></tr>
  <tr><td class="id">13</td><td>GUI displays &amp; input</td><td>buildDisplays(), readPoly() and showText()</td><td class="date">14/12/2026</td><td class="date">15/12/2026</td><td class="dur" align="center" style="text-align:center">4</td><td>Yassin Mostafa</td></tr>
  <tr><td class="id">14</td><td>GUI operations</td><td>buildFunctionRow(), binaryOp(), unaryOp() and findX()</td><td class="date">15/12/2026</td><td class="date">16/12/2026</td><td class="dur" align="center" style="text-align:center">5</td><td>Yassin Khairy</td></tr>
  <tr><td class="id">15</td><td>Output panel &amp; algorithm notes</td><td>buildOutputPanel() and a short explanation of the Durand-Kerner algorithm for the discussion</td><td class="date">16/12/2026</td><td class="date">16/12/2026</td><td class="dur" align="center" style="text-align:center">3</td><td>Mohammed Sokkar</td></tr>
</table>
</body>
</html>
