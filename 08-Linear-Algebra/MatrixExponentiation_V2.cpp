/*
 * ============================================================================
 *  ALGORITHM: Matrix Exponentiation V2 (templated, rectangular matrices)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Generic Matrix<T> with n rows and m columns stored in v[i][j] (0-indexed).
 *  operator* multiplies n x m by m x k (asserts the shapes) in i-k-j loop order
 *  and skips zero entries, which is fast for sparse transition matrices.
 *  API: Matrix<T>(n, m) (zeros), operator*, operator+,
 *       power(k)    - this^k by binary exponentiation, O(n^3 log k),
 *       Identity(n, m), Spower(k) = this^1 + this^2 + ... + this^k.
 *  Difference from MatrixExponentiation.cpp: no global `mod` / mul() needed,
 *  but NO modular reduction is done here at all - T must be a modint-like type
 *  (or the values must stay small). Requires typedef long long ll.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Linear recurrences for huge n (CSES "Fibonacci Numbers",
 *    CSES "Throwing Dice").
 *  - Counting walks of length K in a graph (CSES "Graph Paths I").
 *  - Row-vector times matrix power: build a 1 x n start vector and multiply,
 *    which the rectangular operator* supports directly.
 *  - Geometric sum of matrix powers (POJ 3233 "Matrix Power Series").
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Use it as Matrix<Mint>; with T = long long the products overflow quickly.
 *    If you have no modint, add "% mod" inside operator* and operator+.
 *  - The "v[i][k] == 0" skip requires T to be comparable with 0.
 *  - For max-plus / min-plus algebra, change the inner update to
 *    res = max(res, a + b), initialise with -INF and drop the zero skip.
 *  - Multiply vector * matrix (1 x n) instead of matrix * matrix when answering
 *    many queries: O(n^2) per step with precomputed powers of two.
 *  - Spower recomputes power(k / 2) at each level: O(n^3 log^2 k). The block
 *    matrix [[A, I], [0, I]] gives the same sum with a single power().
 *  - The constructor initialiser lists n, m before v but v is declared first;
 *    it works because the parameters are used, but compilers warn (-Wreorder).
 *
 * ============================================================================
 */

template<class T>
struct Matrix {
    vector<vector<T>>v;
    int n , m;
    Matrix(int n , int m): n(n) , m(m) , v(vector<vector<T>>(n , vector<T>(m , 0))){}
    Matrix<T> operator*(const Matrix<T>&other) {
        assert(m == other.n);
        Matrix<T>res(n , other.m);
        for(int i = 0;i < n;i++) {
            for(int k = 0;k < m;k++) {
                if(v[i][k] == 0)continue;
                for(int j = 0;j < other.m;j++) {
                    res.v[i][j] += v[i][k] * other.v[k][j];
                }
            }
        }
        return res;
    }
    Matrix<T> power(ll k) {
        assert(n == m);
        Matrix<T>res(n , m);
        Matrix a = *this;
        for(int i = 0;i < n;i++)res.v[i][i] = 1;
        while(k > 0) {
            if(k & 1) {
                res = res * a;
            }
            a = a * a;
            k >>=1;
        }
        return res;
    }

    Matrix<T> operator+(const Matrix<T> &b){
        assert(n == b.n && m == b.m);
        Matrix<T> res(b.n , b.m);
        for(int i = 0; i < n; i++){
            for(int j = 0; j < m; j++){
                res.v[i][j] = v[i][j] + b.v[i][j];
            }
        }
        return res;
    }

    Matrix<T> Identity(int n , int m) {
        assert(n == m);
        Matrix<T> res(n ,m);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                res.v[i][j] = 0;
            }
        }
        for (int i = 0; i < n; i++) {
            res.v[i][i] = 1;
        }
        return res;
    }

    Matrix<T> Spower(ll k) {
        if(k == 0)return Matrix(n , m);
        if (k & 1) {
            return *this * (Identity(n , m) + Spower(k - 1));
        }
        return Spower(k / 2) * (Identity(n , m) + power(k / 2));
    }
};
