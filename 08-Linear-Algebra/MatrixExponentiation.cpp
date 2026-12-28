/*
 * ============================================================================
 *  ALGORITHM: Matrix Exponentiation (square matrix struct, modular)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Square matrix of size siz x siz over integers mod `mod`, with binary
 *  exponentiation: FastPower(a, p) computes a^p in O(siz^3 * log p).
 *  API: matrix(siz) (all zeros), operator*, operator+, Trace(),
 *       Identity(siz), ZeroMatrix(siz), FastPower(a, power),
 *       Rotation(a)   - rotates the grid 90 degrees clockwise,
 *       Reflection(a) - mirrors the grid left <-> right,
 *       SumPowers(a, n) = a^1 + a^2 + ... + a^n in O(siz^3 * log^2 n).
 *  Requires (not defined here): a global `mod` and a helper mul(a, b, mod) that
 *  returns a * b % mod without overflow (works with or without int = ll).
 *  0-indexed. MatrixExponentiation_V2.cpp is the templated, rectangular
 *  variant of this file (use that one with a modint type).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - N-th term of a linear recurrence for huge N (CSES "Fibonacci Numbers",
 *    CSES "Throwing Dice").
 *  - Number of walks of exactly K edges in a graph (CSES "Graph Paths I").
 *  - Sum of matrix powers A + A^2 + ... + A^k (POJ 3233 "Matrix Power Series").
 *  - DP over a small state set repeated many times (tilings of a narrow board,
 *    automaton / string counting with K steps).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Build the transition matrix T so that state(i+1) = T * state(i); answer is
 *    FastPower(T, n) times the base vector. Add an extra row/column holding a
 *    constant 1 to handle "+c" terms or prefix sums in the recurrence.
 *  - Every partial sum is reduced, so plain 32-bit int entries are safe for
 *    mod < 2^30 as long as mul() itself multiplies in long long. Exponents
 *    (FastPower, SumPowers) are long long. Entries must be in [0, mod).
 *  - For min-plus / max-plus "distance" products (CSES "Graph Paths II")
 *    replace + by min and * by +, and the identity by 0 on the diagonal and
 *    INF elsewhere.
 *  - Many queries with the same matrix: precompute T^(2^k) and multiply a
 *    vector by the needed powers, O(siz^2 log n) per query.
 *  - SumPowers recomputes FastPower at every halving; if it is too slow use
 *    the block matrix [[A, I], [0, I]] raised to the n-th power instead.
 *  - The names `mul` and `add` are also used by the FWHT files; rename when
 *    combining snippets.
 *
 * ============================================================================
 */

struct matrix {
    int siz;
    vector<vector<int>>mat;
    matrix(int _siz) {
        mat.resize(_siz,vector<int>(_siz));
        siz = _siz;
        for (int i = 0; i < siz; i++) {
            for (int j = 0; j < siz; j++) {
                mat[i][j] = 0;
            }
        }
    }

    matrix operator*(const matrix &b) {
        matrix c(siz);
        for (int i = 0; i < siz; i++) {
            for (int j = 0; j < siz; j++) {
                c.mat[i][j] = 0;
                for (int k = 0; k < siz; k++) {
                    c.mat[i][j] = (c.mat[i][j] + mul(mat[i][k] , b.mat[k][j],mod)) % mod;
                }
                c.mat[i][j] %= mod;
            }
        }
        return c;
    }

    matrix operator+(const matrix &b){
        matrix res(siz);
        for(int i = 0; i < siz; i++){
            for(int j = 0; j < siz; j++){
                res.mat[i][j] = mat[i][j] + b.mat[i][j];
                res.mat[i][j] %= mod;
            }
        }
        return res;
    }

    int Trace() {
        int sum = 0;
        for (int i = 0; i < siz; i++)sum = (sum + mat[i][i] % mod) % mod;
        return sum % mod;
    }
};
matrix Identity(int siz) {
    matrix res(siz);
    for (int i = 0; i < siz; i++) {
        for (int j = 0; j < siz; j++) {
            res.mat[i][j] = 0;
        }
    }
    for (int i = 0; i < siz; i++) {
        res.mat[i][i] = 1;
    }
    return res;
}
matrix ZeroMatrix(int siz) {
    matrix res(siz);
    return res;
}
matrix FastPower(matrix a, long long power) {
    matrix res = Identity(a.siz);
    while (power > 0) {
        if (power & 1) {
            res = res * a;
        }
        power >>= 1ll;
        a = a * a;
    }
    return res;
}
matrix Rotation(const matrix &a){
    matrix res(a.siz);
    int siz = a.siz;
    for(int i = 0; i < siz; i++){
        for(int j = 0; j < siz; j++){
            res.mat[j][siz - 1 - i] = a.mat[i][j];
        }
    }
    return res;
}
matrix Reflection(const matrix &a){
    matrix res(a.siz);
    int siz = a.siz;
    for(int i = 0; i < siz; i++){
        for(int j = 0; j < siz; j++){
            res.mat[i][siz - 1 - j] = a.mat[i][j];
        }
    }
    return res;
}
matrix SumPowers(matrix &a , long long _n) {
    if (_n == 0) return ZeroMatrix(a.siz);
    if (_n & 1) {
        return a * (Identity(a.siz) + SumPowers(a, _n - 1));
    } else {
        return SumPowers(a, _n / 2) * (Identity(a.siz) + FastPower(a, _n / 2));
    }
}
