# Polynomial-Calculator
C++ Polynomial Calculator project using Data Structures to perform polynomial operations such as addition, subtraction, multiplication, and evaluation.

<!doctype html>
<html>
<head>
<meta charset="utf-8">
<title>Tasks distribution</title>
<style>
  body { font-family: "Times New Roman", serif; background: #fff; margin: 20px; }
  h2 { color: #1f3a66; font-weight: normal; font-size: 26px; margin: 0 0 6px 0; }
  table { border-collapse: collapse; border: 2px solid #7b2a2e; }
  th, td { border: 2px solid #7b2a2e; padding: 4px 6px; font-size: 17px; vertical-align: middle; }
  th { background: #36659b; color: #111; font-weight: normal; text-align: center; }
  td { background: #ecf7f6; height: 34px; }
  td.id { background: #fff; text-align: left; width: 26px; }
  td.date, td.dur { text-align: center; white-space: nowrap; }
</style>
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
