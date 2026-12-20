# Lab 4 — Infix and Postfix Expressions

**Course:** Data Structures and Algorithms Laboratory (CS22001)  
**Programme:** B.Tech. CSE, 3rd Semester, Section A  
**Date:** 21/08/2026  
**Language:** C++17

## Questions
1. Convert a numeric infix expression to postfix and evaluate the postfix expression.
2. Convert a symbolic infix expression to postfix.

## Files
| File | Description |
|---|---|
| `Q1_Infix_To_Postfix_Evaluation.cpp` | Numeric infix conversion and postfix evaluation |
| `Q1_Explanation.md` | Q1 algorithm, sample, complexity and pitfalls |
| `Q2_Infix_To_Postfix_Symbolic.cpp` | Symbolic infix-to-postfix conversion |
| `Q2_Explanation.md` | Q2 algorithm, sample, complexity and pitfalls |

## Compile
```bash
g++ -std=c++17 -Wall -Wextra -pedantic Q1_Infix_To_Postfix_Evaluation.cpp -o q1
g++ -std=c++17 -Wall -Wextra -pedantic Q2_Infix_To_Postfix_Symbolic.cpp -o q2
```

## Sample outputs
Q1 input: `5*(6+2)-12/4`  
Postfix: `5 6 2 + * 12 4 / -`  
Result: `37`

Q2 input: `A+(B*C-(D/E↑F)*G)*H`  
Postfix: `A B C * D E F ^ / G * - H * +`  
Compact: `ABC*DEF^/G*-H*+`
