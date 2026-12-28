/*
 * ============================================================================
 *  ALGORITHM: Grid DFS / Flood Fill (4-directional)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Flood-fills one connected region of free cells in a character grid.
 *  e(row, col, matrix) returns true if the cell is inside the grid AND is a
 *  free cell '.'; dfs(i, j, mp) marks the cell as '#' (so the grid itself is
 *  the visited array) and recurses into the 4 neighbours listed in `dir`
 *  (up, right, down, left). O(n * m) total over all calls.
 *  Usage: read the grid as vector<string> (0-indexed); for every cell that is
 *  still '.', call dfs(i, j, grid) and count one component.
 *  Note: the grid is DESTROYED (all visited cells become walls).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Counting Rooms": number of connected '.' regions.
 *  - Number of islands / size of the largest island.
 *  - Check whether two cells are in the same region; lakes surrounded by land.
 *  - Fill from the border to find enclosed areas.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Change the last condition in e() (matrix[row][col] == '.') to match what
 *    counts as passable in your problem.
 *  - Return an int from dfs (1 + sum of children) to get the region size, or
 *    write a component id into a separate `comp` grid instead of '#'.
 *  - Keep a copy of the grid, or use a separate vis array, if the original
 *    characters are needed afterwards.
 *  - Add the 4 diagonal vectors to `dir` (and loop k < 8) for 8-connectivity.
 *  - `auto currentDir = dir[k];` copies a vector on every step; use
 *    `auto &` or plain dx / dy arrays (see GridDirections.cpp) for speed.
 *  - Recursion depth can reach n * m (1e6 on a 1000 x 1000 open grid) and
 *    overflow the stack; switch to BFS with a queue when the grid is large.
 *  - DFS does not give shortest paths; use BFS for distances.
 *
 * ============================================================================
 */

bool e(int row, int col, vector<string>& matrix){
    return row >= 0 && col >= 0 && !matrix.empty()&& row < matrix.size() && col < matrix[0].size() && matrix[row][col]=='.';
}
vector<vector<int>> dir={
    {-1, 0}, // up
    {0, 1}, // right
    {1, 0}, // down
    {0, -1} // left
}; 
void dfs(int i, int j, vector<string>& mp){
    
    if(!e(i, j, mp)) return;
    mp[i][j] = '#';
    
 
    for (int k = 0; k < 4; ++k)
    {
        /* code */
        auto currentDir = dir[k];
        dfs(i+currentDir[0], j+currentDir[1], mp);
    }
}
