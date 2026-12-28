/*
 * ============================================================================
 *  ALGORITHM: Mo's Algorithm on Tree Paths - full program (path MEX queries)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Complete solution: reads n, q, node values, n - 1 edges and q paths (u, v),
 *  and prints the MEX of the values on each path. It builds a binary-lifting
 *  LCA that also records a 2n-long Euler tour (TIN/TOUT = first/last tour index
 *  of a node), maps each path to a tour range (+ the LCA as an extra node when
 *  it is not an endpoint) and runs Mo's algorithm with toggle semantics.
 *  MEX uses value-space sqrt decomposition: O(1) update, O(sqrt(MAXA)) query.
 *  Complexity about O((n + q) * sqrt(n) + q * sqrt(MAXA)). Input is 1-indexed and
 *  converted to 0-indexed. MoOnTree.cpp holds only the Mo snippet of this file
 *  (without the LCA, Euler tour, input parsing and main).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - MEX on a tree path (this exact program).
 *  - SPOJ "COT2 - Count on a Tree II" (swap getMex for a distinct counter).
 *  - Path mode / "how many values occur at least k times on the path".
 *  - Offline path statistics where two sub-answers cannot be merged quickly.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Query mapping in lol(): order so tin[u] <= tin[v]; if lca == u the range
 *    is [TIN[u], TIN[v]], else [TOUT[u], TIN[v]] and the LCA is toggled around
 *    the answer. Reuse this block unchanged for any other path statistic.
 *  - Values are read, decremented and clamped to MAXA - 1, so the printed MEX is
 *    0-based over (value - 1): i.e. (smallest missing positive value) - 1.
 *    Remove the --col[i] if the task wants the MEX over the raw values.
 *  - Input values <= 0 (and values >= MAXA) are sent to the junk bucket
 *    MAXA - 1: they cannot change the smallest missing positive value.
 *  - Limits: col, vis are sized n and answer is sized q at runtime; q is
 *    unbounded. freq/Sqrt are sized by the value bound MAXA = 1e5 + 9, and
 *    since a MEX can reach n the code asserts n < MAXA - 1: raise MAXA for
 *    bigger trees.
 *  - BLOCK is hard-coded to 400; about 2n / sqrt(q) is the tuned choice.
 *  - The LCA struct is the one from LCA_BinaryLifting.cpp plus the Euler tour
 *    (euler, TIN, TOUT).
 *  - maxN, vector a and cur_answer are unused leftovers. DFS is recursive.
 *
 * ============================================================================
 */

#include<bits/stdc++.h>
using namespace std;

#define ll            long long int
const int maxN = 1e6+5;
// topological sort if 1 is not the root always
struct LCA{
    int n , lg;
    vector<vector<int>> G;
    vector<vector<int>> up;
    vector<int> p , dep , tin , tout , t, euler, TOUT, TIN;
    int timer = -1;
    LCA(){}
    LCA(int _n){
        n = _n;
        lg = ceil(log2(n)) + 1;
        up = vector<vector<int>> (n , vector<int> (lg));
        G.resize(n);
        dep.resize(n , -1);
        p.resize(n , -1);
        tin.resize(n);
        tout.resize(n);
        TOUT.resize(n);
        TIN.resize(n);
    }
    void dfs(int a){
        t.push_back(a);
        euler.push_back(a);
        TIN[a] = euler.size()-1;
        tin[a] = ++timer;
        for(auto &b : G[a]){
            if(p[b] == -1){
                p[b] = a;
                up[b][0] = a;
                dep[b] = 1 + dep[a];
                dfs(b);
            }
        }
        euler.push_back(a);
        TOUT[a] = euler.size()-1;
        tout[a] = timer;
    }
    void build(){
        for(int a = 0; a < n; a ++){
            if(dep[a] == -1){
                p[a] = a;
                up[a][0] = a;
                dep[a] = 0;
                dfs(a);
            }
        }
        for(int i = 1; i < lg; i ++){
            for(int a = 0; a < n; a ++){
                int b = up[a][i - 1];
                up[a][i] = up[b][i - 1];
            }
        }
    }
    bool is_ancestor(int a, int b){
        return tin[a] <= tin[b] && tout[a] >= tout[b];
    }
    int kth(int a , int k){
        if(k >= (1 << lg)) return up[a][lg - 1]; // jump past the root: stay at the root
        for(int i = 0; i < lg; i ++)
            if(k >> i & 1)
                a = up[a][i];
        return a;
    }
    int lca(int a , int b){
        if (is_ancestor(a, b))
            return a;
        if (is_ancestor(b, a))
            return b;
        for (int i = lg - 1; i >= 0; i --) {
            if (!is_ancestor(up[a][i], b))
                a = up[a][i];
        }
            return up[a][0]; // p[a]
    }
    int dist(int a , int b){
        int l = lca(a , b);
        return dep[a] + dep[b] - 2 * dep[l];
    }
};
// ---------- Mo on tree structures ----------
const int BLOCK = 400;
struct Query {
    int l, r, id, lca; // lca == -1 means it's included in [l,r]
    bool operator<(Query const& other) const{
        int b1 = l / BLOCK, b2 = other.l / BLOCK;
        if(b1 != b2) return b1 < b2;
        return (b1 & 1) ? (r > other.r) : (r < other.r);
    }
};

// ---------- Replace internals below to fit your query type ----------
vector<int> tin, euler;
const int MAXA = 1e5+9;
int freq[MAXA];
vector<int> col;    // sized n in lol()
int Sqrt[MAXA];
vector<bool> vis;   // sized n in lol()
vector<int> answer; // sized q in lol()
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

void lol() {
    int n, q; cin >> n >> q;
    vector<int> a(n);
    assert(n < MAXA - 1); // mex <= n must stay below the clamp bucket MAXA-1
    col.assign(n, 0);
    vis.assign(n, false);
    answer.assign(q, 0);
    for(int i=0;i<n;++i){
        cin >> col[i], --col[i];
        if(col[i] < 0) col[i] = MAXA-1; // values <= 0 can't affect the answer
        col[i] = min(col[i], MAXA-1);
    }
    LCA lca(n);
    for(int i = 1; i<n; ++i){
        int u, v; cin >> u >> v, --u, --v;
        lca.G[u].push_back(v);
        lca.G[v].push_back(u);
    }
    lca.build();
    euler = lca.euler;

    tin = lca.TIN;
    vector<Query> qu(q);
    for(int i =0; i<q ; ++i){
        int u, v; cin >> u >> v, --u, --v;
        int tu = tin[u], tv = tin[v];
        if(tu>tv) swap(u,v);
        int l = lca.lca(u,v);
        Query Q;
        if(u==l){
            Q.l = tin[u], Q.r = tin[v];
            Q.lca = -1;
        }
        else{
            Q.l = lca.TOUT[u], Q.r = tin[v];
            Q.lca = l;
        }
        Q.id = i;
        qu[i] = Q;
    }
    runMo(qu);
    for(int i =0;i<q;++i){
        cout << answer[i] << '\n';
    }
}

int32_t main()
{
    ios_base::sync_with_stdio(0); cin.tie(0);

    int tt = 1;
    // cin >> tt;
    while (tt--) lol();
    return 0;
}
