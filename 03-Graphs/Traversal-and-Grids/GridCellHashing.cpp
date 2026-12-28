/*
 * ============================================================================
 *  ALGORITHM: Grid Cell Hashing (map cell (i, j) to a single node id)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Precomputes hash[i][j] = i * m + j for an n x m grid, giving each cell a
 *  unique id in [0, n * m). This lets you treat a grid as an ordinary graph
 *  and reuse 1D structures (DSU, dist arrays, adjacency lists, flow nodes).
 *  O(n * m) time and memory. Snippet to paste inside a function where `n`
 *  (rows) and `m` (columns) are already defined; 0-indexed.
 *  The same lines also appear inside GridGraphs.cpp together with the
 *  direction arrays.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - DSU on a grid: merge neighbouring cells, count islands as cells are added.
 *  - CSES "Counting Rooms" / "Labyrinth" style BFS with 1D dist / parent arrays.
 *  - Building flow or matching graphs on a chessboard (domino tiling as
 *    bipartite matching between black and white cells).
 *  - Dijkstra on a grid with states stored in a flat array.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Inverse mapping: i = id / m, j = id % m. Multiply by m (columns), not n;
 *    mixing them up is the classic bug on non-square grids.
 *  - You often do not need the table at all: write a lambda
 *    `auto id = [&](int i, int j) { return i * m + j; };`.
 *  - Extra state layers: id = (i * m + j) * K + state (keys held, direction,
 *    parity) for BFS over (cell, state).
 *  - The name `hash` shadows std::hash when `using namespace std` is active;
 *    it works as a local variable but fails as a global. Rename to `cid`.
 *  - For n * m up to 1e6 allocate flat arrays of size n * m rather than
 *    vector<vector<...>> to save memory and time.
 *
 * ============================================================================
 */

    vector<vector<int>> hash(n , vector<int> (m));
    for(int i = 0; i < n; i ++)
        for(int j = 0; j < m; j ++)
            hash[i][j] = i * m + j;
