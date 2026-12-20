# Q2 — Infix to Postfix Conversion (Symbolic)

## Approach
Use the operator-stack method (Shunting-yard algorithm):
- Identifiers and operands are appended directly to the output.
- Push opening parentheses.
- On a closing parenthesis, pop until the matching opening parenthesis.
- Pop operators with higher precedence before pushing the current operator.
- Exponentiation is right-associative, so equal-precedence exponentiation operators are not popped.

The program accepts `↑` as exponentiation and prints it as `^` in postfix.

## Sample
Input: `A+(B*C-(D/E↑F)*G)*H`

Postfix: `A B C * D E F ^ / G * - H * +`

Compact form: `ABC*DEF^/G*-H*+`

## Complexity
- Time: O(n), as each token/operator is processed and pushed/popped at most once.
- Auxiliary space: O(n) for the operator stack and output.

## Common mistakes
- Forgetting that `^` is right-associative.
- Popping the opening parenthesis into the output.
- Treating a multi-character identifier as separate operands.
## Input assumptions

The parser requires balanced parentheses and explicit binary operators. Multi-character identifiers are treated as one operand. Unary operators and implicit multiplication are outside this implementation's supported expression grammar.
