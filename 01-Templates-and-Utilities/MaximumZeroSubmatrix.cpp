/*
 * ============================================================================
 *  ALGORITHM: Largest All-Zero Submatrix (monotonic stack, O(n*m))
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Given an n x m 0/1 matrix, returns the AREA of the largest axis-parallel
 *  rectangle that contains only zeros. For each row i it keeps d[j] = last row
 *  <= i with a 1 in column j (-1 if none), so (i - d[j]) is the height of the
 *  zero column ending at row i. Two monotonic stack passes find for every j
 *  the nearest column to the left (d1) and to the right (d2) with a shorter
 *  zero column; candidate area = (i - d[j]) * (d2[j] - d1[j] - 1).
 *  Time O(n*m), extra memory O(m). 0-indexed; call zero_matrix(a).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Maximal rectangle in a binary grid (CSES "Maximum Building I").
 *  - Largest rectangle in a histogram (the inner two passes are exactly that;
 *    CSES "Advertisement", SPOJ "HISTOGRA").
 *  - Largest free plot of land / biggest empty table in a room with obstacles.
 *  - Counting all-zero submatrices (same stack idea, sum instead of max).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Largest all-ones rectangle: test "a[i][j] == 0" instead of "== 1".
 *    For a char grid test against the obstacle character.
 *  - Largest square: replace the area by min(height, width) squared, or use
 *    the simple dp[i][j] = 1 + min of three neighbours.
 *  - To recover the rectangle store i, d[j], d1[j], d2[j] when ans improves:
 *    rows d[j]+1..i, columns d1[j]+1..d2[j]-1.
 *  - Max perimeter or "fits a h x w table": change the formula in the last
 *    loop; all maximal rectangles are enumerated there.
 *  - The matrix is passed BY VALUE (copied each call): change the parameter
 *    to a const reference for big grids.
 *  - Result is int: area up to n*m fits, but with weights use long long.
 *  - An empty matrix (n == 0) crashes on a[0].size().
 *
 * ============================================================================
 */

int zero_matrix(vector<vector<int>> a) {
    int n = a.size();
    int m = a[0].size();

    int ans = 0;
    vector<int> d(m, -1), d1(m), d2(m);
    stack<int> st;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (a[i][j] == 1)
                d[j] = i;
        }

        for (int j = 0; j < m; ++j) {
            while (!st.empty() && d[st.top()] <= d[j])
                st.pop();
            d1[j] = st.empty() ? -1 : st.top();
            st.push(j);
        }
        while (!st.empty())
            st.pop();

        for (int j = m - 1; j >= 0; --j) {
            while (!st.empty() && d[st.top()] <= d[j])
                st.pop();
            d2[j] = st.empty() ? m : st.top();
            st.push(j);
        }
        while (!st.empty())
            st.pop();

        for (int j = 0; j < m; ++j)
            ans = max(ans, (i - d[j]) * (d2[j] - d1[j] - 1));
    }
    return ans;
}
