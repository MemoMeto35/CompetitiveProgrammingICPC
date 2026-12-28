/*
 * ============================================================================
 *  ALGORITHM: 2D Fenwick Tree (point update, prefix rectangle sum)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Fenwick tree over a grid: update(x, y, val) adds val to cell (x, y) and
 *  query(x, y) returns the sum of the rectangle (1,1)..(x,y), both in
 *  O(log^2 n). Memory O(maxN^2) in the global array fen. Unlike the templated
 *  0-indexed FenwickTree.cpp, this one is 1-INDEXED (x, y in 1..n; index 0
 *  would loop forever in update) and uses globals: you must define ll,
 *  the constant maxN (> n) and set the global n before use. Both dimensions
 *  use the same bound n (square grid).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Grid with cell toggles and sub-rectangle sum queries
 *    (CSES "Forest Queries II", SPOJ "MATSUM").
 *  - Counting points in a rectangle with online insertions (small coords).
 *  - 2D range add + point query via 2D difference array
 *    (flip-a-rectangle / query-a-cell problems such as POJ "Matrix").
 *  - Dominance counting (pairs with a_i < a_j and b_i < b_j) on small ranges.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Rectangle (x1,y1)..(x2,y2): query(x2,y2) - query(x1-1,y2)
 *    - query(x2,y1-1) + query(x1-1,y1-1).
 *  - Rectangular n x m grid: add a global m and use "j <= m" in the inner
 *    loop of update.
 *  - Setting a cell to a value: keep the raw grid and update with the delta.
 *  - Rectangle add + point query: do 4 updates (+v at (x1,y1), -v at
 *    (x1,y2+1), -v at (x2+1,y1), +v at (x2+1,y2+1)); cell value = query(x,y).
 *  - Memory: maxN = 1000 with ll is 8 MB, maxN = 5000 is 200 MB. For large
 *    coordinates go offline (sort + 1D BIT, or CDQ) or compress per row
 *    (BIT of sorted vectors).
 *  - XOR variant: replace += by ^= for flip / parity problems.
 *  - Multi-test: clear fen[1..n][1..n] only, not the whole array.
 *
 * ============================================================================
 */

int n; 
ll fen[maxN][maxN];
void update(int x, int y, ll val){
    for(int i = x;i<=n;i+=-i&i){
        for(int j =y; j<=n; j+=-j&j){
            fen[i][j]+=val;
        }
    }
}
ll query(int x, int y){
    ll sum = 0;
    for(int i = x; i>0;i-=-i&i){
        for(int j = y; j>0; j-=-j&j){
            sum+=fen[i][j];
        }
    }
    return sum;
}
