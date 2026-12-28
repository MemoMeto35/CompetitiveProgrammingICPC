/*
 * ============================================================================
 *  ALGORITHM: Mo's Algorithm on Tree Paths (core snippet, MEX of path colors)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Answers offline path queries by flattening the tree into an Euler tour of
 *  length 2n (each node appears at its entry and exit) and running Mo's
 *  algorithm on tour ranges; a node seen twice in the range cancels out
 *  (toggle). Here each query returns the MEX of col[] on the path, using sqrt
 *  decomposition over values: O(1) add/remove, O(sqrt(MAXA)) per MEX.
 *  Total about O((n + q) * sqrt(n) + q * sqrt(MAXA)).
 *  This file is only the Mo part and expects from the surrounding code: BLOCK,
 *  MAXN, col[], euler (node at each tour index), tin[] (entry index of a node)
 *  and answer[]. MoOnTree_Mex.cpp is the full runnable program (LCA, Euler tour
 *  and query construction included) built around this same snippet.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - SPOJ "COT2 - Count on a Tree II" (distinct values on a path).
 *  - MEX of values on a tree path.
 *  - Most frequent value / number of values appearing exactly k times on a path.
 *  - Any path query with easy add/remove of a node but no fast merge.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Building a query for path (u, v) with tin[u] <= tin[v] and l = lca(u, v):
 *    if l == u use [tin[u], tin[v]] with lca = -1; otherwise use
 *    [tout[u], tin[v]] with lca = l (the LCA is not inside that range, so runMo
 *    toggles it in, answers, and toggles it back out).
 *  - Change add_node / remove_node / getMex for other statistics (distinct
 *    count: keep a counter; sum of squares of frequencies; etc.).
 *  - Values on edges: put each edge on its deeper endpoint and never toggle the
 *    LCA (drop the two lca toggles).
 *  - BLOCK should be about 2n / sqrt(q) (tour length is 2n); the odd-even
 *    ordering in operator< is already applied.
 *  - Values must lie in [0, MAXA); compress or clamp larger ones (a MEX never
 *    exceeds n). getMex asserts if every value below MAXA is present.
 *  - Sqrt[] only needs about MAXA / BLOCKA cells; cur_answer is unused.
 *  - With updates, extend to Mo with time (3D Mo) on the same Euler ranges.
 *
 * ============================================================================
 */

// ---------- Mo on tree structures ----------
struct Query {
    int l, r, id, lca; // lca == -1 means it's included in [l,r]
    bool operator<(Query const& other) const{
        int b1 = l / BLOCK, b2 = other.l / BLOCK;
        if(b1 != b2) return b1 < b2;
        return (b1 & 1) ? (r > other.r) : (r < other.r);
    }
};

// ---------- Replace internals below to fit your query type ----------
const int MAXA = 1e5+9;
int freq[MAXA]; 
int Sqrt[MAXA];
bool vis[MAXN]; 
int cur_answer = 0; 
const int BLOCKA = sqrt(MAXA) + 9;

void add_node(int node){
    int v = col[node];
    if(++freq[v] == 1) Sqrt[v / BLOCKA]++;
}


void remove_node(int node){
    int v = col[node];
    if(--freq[v] == 0) Sqrt[v / BLOCKA]--;
}

// toggle by euler index (idx is 0..2*n-1)
void toggle(int idx){
    int node = euler[idx];
    if(vis[node] == 1){
        remove_node(node);
        vis[node] = 0;
    } else {
        add_node(node);
        vis[node] = 1;
    }
}

int getMex(){
    for(int l = 0; l < MAXA; l += BLOCKA){
        int r = min(MAXA , l + BLOCKA) - 1;
        int b = l / BLOCKA;
        if(Sqrt[b] == r-l+1) continue;
        while(freq[l]) ++l;
        return l;
    }
    assert(false);
}

void runMo(vector<Query> &queries){
    sort(queries.begin(), queries.end());

    int mo_l = 0, mo_r = -1;
    for(auto &qu : queries){
        while(mo_l > qu.l) toggle(--mo_l);
        while(mo_r < qu.r) toggle(++mo_r);
        while(mo_r > qu.r) toggle(mo_r--);
        while(mo_l < qu.l) toggle(mo_l++);

        if(qu.lca != -1) toggle(tin[qu.lca]);

        answer[qu.id] = getMex();

        if(qu.lca != -1) toggle(tin[qu.lca]);
    }
}
