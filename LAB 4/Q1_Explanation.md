# Q1 — Infix to Postfix Conversion and Evaluation

## Approach
1. Scan the infix expression from left to right.
2. Send each complete number (including decimal numbers) directly to the postfix output.
3. Push `(` onto the operator stack.
4. On `)`, pop operators until the matching `(`.
5. For an operator, pop higher-precedence operators first. For equal precedence, pop unless the incoming operator is exponentiation (`^`), because exponentiation is right-associative.
6. Evaluate the postfix tokens using a stack of numbers: operands are pushed; an operator pops the right operand and then the left operand, performs the operation, and pushes the result.

The upward arrow `↑` is accepted as another notation for exponentiation.

## Sample
Input: `5*(6+2)-12/4`

Postfix: `5 6 2 + * 12 4 / -`

Evaluation: `6+2=8`, `5*8=40`, `12/4=3`, `40-3=37`.

## Complexity
- Conversion: O(n) time and O(n) auxiliary space.
- Evaluation: O(k) time and O(k) stack space, where k is the number of postfix tokens.

## Important points
- Preserve operand order during evaluation: pop right first, then left.
- Division by zero is rejected.
- Parentheses control the order of operations.
- This implementation expects a valid arithmetic expression with binary operators and numeric operands.
## Input assumptions and validation

The parser requires balanced parentheses and numeric operands separated by binary operators. It rejects unmatched parentheses and malformed decimal tokens. Unary plus/minus (for example, `-5`) and implicit multiplication (for example, `2(3+4)`) are not supported by this version; write expressions using explicit binary operations.
