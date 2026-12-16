#include <bits/stdc++.h>
using namespace std;
using cd = complex<double>;
const int N = 6;
const double EPS = 1e-12;
using Matrix = array<array<cd, N>, N>;

double vecNorm(const array<cd, N>& v, int start) {
    double s = 0;
    for (int i = start; i < N; i++) s += norm(v[i]);
    return sqrt(s);
}

// Householder QR factorization: A = Q * R.
void qrDecompose(const Matrix& A, Matrix& Q, Matrix& R) {
    R = A;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            Q[i][j] = (i == j ? cd(1.0, 0.0) : cd(0.0, 0.0));

    for (int k = 0; k < N - 1; k++) {
        array<cd, N> v{};
        for (int i = k; i < N; i++) v[i] = R[i][k];
        double nx = vecNorm(v, k);
        if (nx < EPS) continue;

        cd x0 = v[k];
        cd phase = (abs(x0) < EPS) ? cd(1.0, 0.0) : x0 / abs(x0);
        cd alpha = -phase * nx;
        v[k] -= alpha;
        double nv = vecNorm(v, k);
        if (nv < EPS) continue;
        for (int i = k; i < N; i++) v[i] /= nv;

        // R <- H * R, H = I - 2*v*v^H.
        for (int j = k; j < N; j++) {
            cd dot = 0.0;
            for (int i = k; i < N; i++) dot += conj(v[i]) * R[i][j];
            for (int i = k; i < N; i++) R[i][j] -= 2.0 * v[i] * dot;
        }
        // Q <- Q * H.
        for (int i = 0; i < N; i++) {
            cd dot = 0.0;
            for (int j = k; j < N; j++) dot += Q[i][j] * v[j];
            for (int j = k; j < N; j++) Q[i][j] -= 2.0 * dot * conj(v[j]);
        }
    }
}

cd wilkinsonShift(const Matrix& A) {
    cd a = A[N-2][N-2], b = A[N-2][N-1];
    cd c = A[N-1][N-2], d = A[N-1][N-1];
    cd disc = sqrt((a-d)*(a-d) + 4.0*b*c);
    cd l1 = (a+d+disc)/2.0, l2 = (a+d-disc)/2.0;
    return abs(l1-d) < abs(l2-d) ? l1 : l2;
}

double lowerNorm(const Matrix& A) {
    double s = 0;
    for (int i = 1; i < N; i++)
        for (int j = 0; j < i; j++) s += norm(A[i][j]);
    return sqrt(s);
}

int main() {
    Matrix A{};
    cout << "Enter the 36 elements of the 6 x 6 matrix row-wise:\n";
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            double x; cin >> x;
            A[i][j] = cd(x, 0.0);
        }

    const int MAX_ITER = 12000;
    const double TOL = 1e-10;
    bool converged = false;
    for (int it = 0; it < MAX_ITER; it++) {
        double scale = 1.0;
        for (int i = 0; i < N; i++) scale += abs(A[i][i]);
        if (lowerNorm(A) <= TOL * scale) { converged = true; break; }

        cd mu = wilkinsonShift(A);
        Matrix B = A, Q{}, R{};
        for (int i = 0; i < N; i++) B[i][i] -= mu;
        qrDecompose(B, Q, R);

        Matrix next{};
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++) {
                for (int k = 0; k < N; k++) next[i][j] += R[i][k] * Q[k][j];
                if (i == j) next[i][j] += mu;
            }
        A = next;
    }

    if (!converged && lowerNorm(A) > 1e-7) {
        cout << "QR iteration did not converge sufficiently. Try a better-scaled matrix.\n";
        return 0;
    }

    vector<double> realEigen;
    const double REAL_TOL = 1e-7;
    for (int i = 0; i < N; i++) {
        cd lambda = A[i][i];
        if (abs(lambda.imag()) <= REAL_TOL * (1.0 + abs(lambda.real())))
            realEigen.push_back(lambda.real());
    }
    sort(realEigen.begin(), realEigen.end());

    if (realEigen.empty()) {
        cout << "No real eigenvalue was detected within the numerical tolerance.\n";
    } else {
        cout << fixed << setprecision(8);
        cout << "Approximate real eigenvalue(s):\n";
        for (double x : realEigen) cout << x << '\n';
    }
    cout << "\nNote: Eigenvalues are numerical approximations; tolerance determines whether a value is treated as real.\n";
    return 0;
}
