/*
 * ============================================================================
 *  ALGORITHM: Gaussian (Gauss-Jordan) Elimination modulo a prime
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Solves the linear system A * x = b (mod MOD) given as an n x (m+1) augmented
 *  matrix (n equations, m unknowns, last column = right-hand side).
 *  For every row it takes the first non-zero column as pivot, scales the row by
 *  the modular inverse (Fermat, so MOD must be prime) and eliminates that column
 *  from ALL other rows (reduced row echelon form, no row swaps needed).
 *  Complexity: O(n^2 * m) time, O(n * m) memory.
 *  API: gaussian_mod(matrix) -> vector of m values (0-indexed unknowns).
 *       Returns {} if the system is inconsistent. Free variables are set to 0.
 *  Requires: typedef long long ll; MOD = 1e9+7 by default; entries in [0, MOD).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Solve a system of linear equations modulo a prime
 *    (Library Checker "System of Linear Equations").
 *  - Expected value / probability DP on graphs with cycles (random walks),
 *    where states depend on each other and answers are needed mod p.
 *  - Finding coefficients of a linear recurrence or polynomial from samples.
 *  - Rank of a matrix, number of solutions = MOD^(m - rank).
 *  - "Lights out" style problems when MOD is replaced by 2.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Rank = number of rows with lead[i] != -1; unique solution iff rank == m.
 *    Return lead[] / rank as well if you must distinguish unique vs many.
 *  - The empty vector means "no solution", but it is also returned for n == 0
 *    and is indistinguishable from a valid answer when m == 0. Use a flag if
 *    that matters.
 *  - Normalize the input first: negative entries are not reduced before use,
 *    so pass ((v % MOD) + MOD) % MOD.
 *  - For MOD = 2 replace rows by bitset<M> and the elimination by XOR:
 *    O(n^2 * m / 64).
 *  - For doubles: choose the row with the largest |value| as pivot (partial
 *    pivoting) and compare with an EPS instead of "!= 0".
 *  - To get a determinant or an inverse matrix, track the scaling factors or
 *    augment with the identity instead of a single RHS column.
 *
 * ============================================================================
 */

// [x1, x2, x3 | RHS1]
// [x1, x2, x3 | RHS2]
// [x1, x2, x3 | RHS3]
const ll MOD = 1000000007;
int modpow(ll a, ll b) {
    ll r = 1;
    while (b > 0) {
        if (b & 1) r = (r * a) % MOD;
        a = (a * a) % MOD;
        b >>= 1;
    }
    return r;
}

int inverse(ll x) {
    return modpow(x, MOD - 2);
}
/*
    Solves an n × (m+1) augmented matrix system:
    A * x = b   (mod MOD)
    Complexity: n^2 * m;
*/
vector<int> gaussian_mod(vector<vector<int>> matrix) {
    int n = matrix.size();
    if (n == 0) return {};
    int m = matrix[0].size() - 1;

    vector<int> lead(n, -1); 
    for (int i = 0; i < n; i++) {
        int pivot = -1;
        for (int j = 0; j < m; j++) {
            if (matrix[i][j] != 0) {
                pivot = j;
                break;
            }
        }
        if (pivot == -1) {
            if (matrix[i][m] != 0) return {};
            continue;
        }
        lead[i] = pivot;
        int inv = inverse(matrix[i][pivot]);
        for (int k = 0; k <= m; k++)
            matrix[i][k] = (matrix[i][k] *1LL* inv) % MOD;
        for (int r = 0; r < n; r++) {
            if (r == i) continue;
            if (matrix[r][pivot] == 0) continue;
            int f = matrix[r][pivot];
            for (int k = 0; k <= m; k++) {
                matrix[r][k] = (matrix[r][k] - f * 1LL * matrix[i][k]) % MOD;
                if (matrix[r][k] < 0) matrix[r][k] += MOD;
            }
        }
    }
    vector<int> sol(m, 0);
    for (int i = 0; i < n; i++) {
        if (lead[i] != -1) {
            sol[lead[i]] = matrix[i][m];
        }
    }
    return sol;
}
 
