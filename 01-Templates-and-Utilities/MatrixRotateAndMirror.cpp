/*
 * ============================================================================
 *  ALGORITHM: Square Matrix Rotation (90 degrees clockwise) and Mirror
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  rotate90(a) returns a new n x n matrix equal to a rotated 90 degrees
 *  CLOCKWISE (b[i][j] = a[n-1-j][i]). mirror(a) returns a flipped left-right
 *  (every row reversed, b[i][j] = a[i][n-1-j]). Both are O(n^2), 0-indexed,
 *  do not modify the input and work only on SQUARE vector<vector<int>> grids.
 *  Combining them generates all 8 symmetries of a square (4 rotations, each
 *  optionally mirrored).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - "Are these two grids the same up to rotation / reflection?" (try all 8).
 *  - Puzzle / tiling simulation where pieces can be rotated and flipped.
 *  - Canonical form of a pattern: take the lexicographically smallest of the
 *    8 transformed grids, then hash or compare.
 *  - Reusing one-direction code: solve "sweep to the right" once and apply it
 *    on the 4 rotations instead of writing 4 directional cases (e.g. 2048
 *    style moves, rays in 4 directions).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - All 8 symmetries: for r in 0..3 { use a; use mirror(a); a = rotate90(a); }
 *  - Counter-clockwise rotation: b[i][j] = a[j][n-1-i] (or rotate90 3 times).
 *    180 degrees: b[i][j] = a[n-1-i][n-1-j]. Transpose: b[i][j] = a[j][i].
 *    Vertical flip (up-down): b[i][j] = a[n-1-i][j].
 *  - Rectangular n x m grid: allocate b as m x n and use
 *    b[i][j] = a[n-1-j][i] with i < m, j < n; the current code would read
 *    out of bounds because it assumes rows == columns.
 *  - For character grids change vector<vector<int>> to vector<string>.
 *  - mirror takes a non-const reference, so it cannot be called directly on a
 *    temporary such as mirror(rotate90(a)); add const to the parameter.
 *
 * ============================================================================
 */

vector<vector<int>> rotate90(const vector<vector<int>> &a) {
    int n = a.size();
    vector<vector<int>> b(n, vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            b[i][j] = a[n - 1 - j][i];
    return b;
}
vector<vector<int>> mirror(vector<vector<int>>&a){
    int n = a.size();
    vector<vector<int>> b(n, vector<int>(n));
    for(int i=0;i<n;++i){
        for(int j = 0;j<n;++j){
            b[i][j] = a[i][n-j-1];
        }
    }
    return b;
}
