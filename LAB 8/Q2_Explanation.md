# Q2 — Real Eigenvalues of a 6 × 6 Matrix Using QR Algorithm

## Idea
An eigenvalue λ satisfies A v = λ v for some non-zero vector v. A real matrix can have real or complex eigenvalues.

This program uses the shifted QR algorithm:
1. Read all 36 matrix entries at runtime.
2. Factor the shifted matrix A − μI as Q R, where Q is unitary and R is upper triangular.
3. Form the next iterate R Q + μI.
4. Choose μ using the Wilkinson shift from the trailing 2 × 2 block to improve convergence.
5. When entries below the diagonal become sufficiently small, treat diagonal entries as approximations to eigenvalues.
6. Keep values whose imaginary part is negligible relative to their real part.

Householder reflections are used for QR factorization. Complex arithmetic is used internally so non-real conjugate eigenvalues can also be distinguished from real ones.

## Numerical tolerance
The program uses an iteration tolerance and a separate imaginary-part tolerance. A computed value is reported as real when:
abs(imaginary part) <= 1e-7 * (1 + abs(real part)).

Eigenvalues are numerical approximations. Very ill-conditioned matrices or difficult repeated eigenvalues may require more robust implementations or higher precision. If the iteration does not converge sufficiently, the program reports that instead of claiming an answer.

## Complexity
For a fixed 6 × 6 matrix, one dense QR iteration is O(6^3); with I iterations, work is O(I × 6^3). More generally, dense QR iteration is O(I n^3). Matrix storage is O(6^2).

## Viva points
- Eigenvalues are roots of det(A − λI) = 0.
- QR iteration is a numerical method for approximating all eigenvalues.
- A real matrix may have complex eigenvalues, but non-real eigenvalues occur in conjugate pairs.
- A tiny imaginary part can be a rounding artifact, so a tolerance is used.
