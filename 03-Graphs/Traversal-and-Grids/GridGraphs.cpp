/*
 * ============================================================================
 *  ALGORITHM: Grid Graph Toolkit (directions + bounds lambda + cell ids)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  One paste-in block with everything needed to treat an n x m grid as a
 *  graph (0-indexed, x = row, y = column, `n` and `m` already defined):
 *    dx, dy       : 4 orthogonal moves in the order Right, Left, Down, Up
 *    inside(i, j) : lambda bounds check
 *    ds = "RLDU"  : move letters aligned with dx / dy
 *    hash[i][j]   : i * m + j, unique id of each cell in [0, n * m)
 *  followed by ALTERNATIVE dx / dy sets kept as comments: diagonal moves, all
 *  8 knight moves, and 4 "half" knight moves (one per opposite pair).
 *  It merges GridDirections.cpp (which names the alternatives dx1..dx3) and
 *  GridCellHashing.cpp into a single snippet.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Counting Rooms", "Labyrinth", "Monsters" (grid BFS / DFS).
 *  - CSES "Knight's Tour" and minimum knight moves.
 *  - 0-1 BFS / Dijkstra on grids with weighted or breakable cells.
 *  - DSU over cells (islands appearing over time) using hash[i][j].
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Only the orthogonal dx / dy pair is active. The diagonal, knight and
 *    half-knight pairs are commented out: uncomment one and comment the
 *    orthogonal pair (ds = "RLDU" then no longer applies), or give them other
 *    names as in GridDirections.cpp. Inline snippet: paste inside a function.
 *  - BFS template: pop (i, j); for k in 0..3: ni = i + dx[k], nj = j + dy[k];
 *    if inside(ni, nj) and free and unvisited, set dist and push.
 *  - Opposite move of k is k ^ 1 in the RLDU ordering; store k per cell to
 *    rebuild the path string from ds.
 *  - Decode an id with i = id / m, j = id % m (m is the column count).
 *  - `hash` shadows std::hash; keep it local or rename it.
 *  - For 8-neighbour movement concatenate the orthogonal and diagonal arrays
 *    into one pair of size-8 arrays.
 *
 * ============================================================================
 */

    vector<int> dx = {0 , 0 , 1 , -1};
    vector<int> dy = {1 , -1 , 0 , 0};

    auto inside = [&](int i, int j){
        return i >= 0 && j >= 0 && i < n && j < m;
    };

    string ds = "RLDU";
    vector<vector<int>> hash(n , vector<int> (m));
    for(int i = 0; i < n; i ++)
        for(int j = 0; j < m; j ++)
            hash[i][j] = i * m + j;


    // ALTERNATIVE move sets: uncomment ONE pair to replace dx / dy above

    // diagonal
    // vector<int> dx = {1, 1, -1, -1};
    // vector<int> dy = {1, -1, 1, -1};

    // knight
    // vector<int> dx = {1 , 1 , -1 , -1 , 2 , 2 , -2 , -2};
    // vector<int> dy = {2 , -2 , 2 , -2 , 1 , -1 , 1 , -1};
    // half knight (one move of each opposite pair)
    // vector<int> dx = {1 , -1 , 2 , -2};
    // vector<int> dy = {2 , 2 , 1 , 1};

// _____________________________________________________________________________________________________
