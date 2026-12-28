/*
 * ============================================================================
 *  ALGORITHM: Grid Direction Arrays (4-neighbour, diagonal, knight moves)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Utility snippet for moving on an n x m grid (0-indexed, x = row, y = col):
 *    e(i, j)    : bounds check using outer `n` and `m`
 *    dx, dy     : 4 orthogonal moves, in the order Right, Left, Down, Up
 *    ds = "RLDU": letter of move k, aligned with dx[k], dy[k]
 *    dx1, dy1   : the 4 diagonal moves
 *    dx2, dy2   : all 8 knight moves
 *    dx3, dy3   : 4 knight moves, one from each opposite pair (all have dy > 0)
 *  Neighbour k of (i, j) is (i + dx[k], j + dy[k]). GridGraphs.cpp contains
 *  the same arrays as a lambda-based snippet plus cell hashing.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Labyrinth": BFS shortest path and print it with the letters in ds.
 *  - CSES "Monsters": multi-source BFS on a grid.
 *  - CSES "Knight's Tour" and knight shortest-path problems (dx2 / dy2).
 *  - Bishop / diagonal reachability (dx1 / dy1), 8-connected flood fill
 *    (dx + dx1 together).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Path reconstruction: store the move index k used to enter each cell, walk
 *    back with (i - dx[k], j - dy[k]), then reverse the collected ds[k].
 *  - Opposite of move k in this ordering is k ^ 1 (R <-> L, D <-> U); handy
 *    for "no U-turn" states and bidirectional edges.
 *  - Use dx3 / dy3 when each unordered pair of attacking knights should be
 *    considered once (e.g. adding undirected edges without duplicates).
 *  - Add the "cell is not a wall" test to e() or check it separately.
 *  - If the problem uses (x, y) = (column, row) or y grows upwards, the
 *    letters in ds no longer match; re-derive them instead of trusting "RLDU".
 *  - `bool e(...)` is written as a normal function while the arrays look
 *    function-local: at local scope turn e into a lambda (as in GridGraphs.cpp).
 *
 * ============================================================================
 */

    bool e(int i, int j){
        return i>=0&&j>=0&&i<n&&j<m;
    }

    vector<int> dx = {0 , 0 , 1 , -1};
    vector<int> dy = {1 , -1 , 0 , 0};
    string ds = "RLDU"; // directions
    // diagonal
    vector<int> dx1 = {1, 1, -1, -1};
    vector<int> dy1 = {1, -1, 1, -1};

    // knight
    vector<int> dx2 = {1 , 1 , -1 , -1 , 2 , 2 , -2 , -2};
    vector<int> dy2 = {2 , -2 , 2 , -2 , 1 , -1 , 1 , -1};
    vector<int> dx3 = {1 , -1 , 2 , -2};
    vector<int> dy3 = {2 , 2 , 1 , 1};
