/*
 * ============================================================================
 *  ALGORITHM: Hungarian Algorithm (min-cost assignment, Kuhn-Munkres)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Solves the assignment problem: match each of n rows to a distinct column
 *  (n <= m) minimising the total cost, in O(n^2 * m) with potentials u[], v[].
 *  Usage: doHungarian(A, n, m) where A is 1-INDEXED, A[1..n][1..m] (so the
 *  matrix needs n + 1 rows and m + 1 columns); it returns the minimum total
 *  cost. Requires `ll` (long long) and a constant INF larger than any cost sum.
 *  Internally p[j] = row assigned to column j. To get the matching, pass an
 *  optional 4th argument: vector<int> as; doHungarian(A, n, m, &as); then
 *  as[row] = column (1-indexed, size n + 1).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Classic assignment: n workers, n jobs, minimise total cost
 *    (CSES "Task Assignment" can be solved this way).
 *  - Maximum weight bipartite matching (negate the costs).
 *  - Minimum-cost perfect matching between two point sets.
 *  - Small-n matching subproblems inside DP or geometry tasks.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Maximise instead of minimise: pass -cost and negate the returned value.
 *  - Need the actual matching: pass a vector<int>* as the 4th argument; on
 *    return (*res)[i] is the column given to row i. Omit it to get cost only.
 *  - Forbidden pairs: give them a big cost (well below INF so sums do not
 *    overflow), then check whether the optimum used one.
 *  - Rectangular case must have rows <= columns; transpose if n > m. To allow
 *    rows to stay unmatched, add dummy zero-cost columns.
 *  - All cost arithmetic is in ll, so large costs are fine as long as
 *    n * max|cost| stays well below INF (and INF + INF does not overflow).
 *  - j1 is uninitialised until some column is free; with n <= m this always
 *    happens, but n > m makes the code misbehave.
 *
 * ============================================================================
 */

// n jobs have to be done by m people, n<=m;
// optional: pass a vector<int>* to receive assignment[i] = column given to row i (1-indexed);
ll doHungarian(vector<vector<ll>>&A, int n, int m, vector<int> *res = nullptr){
    vector<ll> u (n+1), v (m+1), p (m+1), way (m+1);
    for (int i=1; i<=n; ++i) {
        p[0] = i;
        int j0 = 0;
        vector<ll> minv (m+1, INF);
        vector<bool> used (m+1, false);
        do {
            used[j0] = true;
            ll i0 = p[j0],  delta = INF,  j1;
            for (int j=1; j<=m; ++j)
                if (!used[j]) {
                    ll cur = A[i0][j]-u[i0]-v[j];
                    if (cur < minv[j])
                        minv[j] = cur,  way[j] = j0;
                    if (minv[j] < delta)
                        delta = minv[j],  j1 = j;
                }
            for (int j=0; j<=m; ++j)
                if (used[j])
                    u[p[j]] += delta,  v[j] -= delta;
                else
                    minv[j] -= delta;
            j0 = j1;
        } while (p[j0] != 0);
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }
    vector<int> assignment(n+1);
    for (int j=1; j<=m; ++j)
        assignment[p[j]] = j;
    if (res) *res = assignment;

    return -v[0];
}
