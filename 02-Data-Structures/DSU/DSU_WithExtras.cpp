/*
 * ============================================================================
 *  ALGORITHM: DSU Variants Collection (plain, bipartite parity, rollback)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Three independent structs with distinct names, separated by comment lines:
 *  copy the one you need. All 0-indexed. Needs C++17 (structured bindings).
 *  1) DSU: path compression only, no union by size; simpler than DSU.cpp.
 *  2) DSUBipartite: p[x] = {parent, parity}; merge(x, y) adds a "different
 *     colour" edge and returns whether the component is bipartite. Same logic
 *     as DSU_Bipartite.cpp but with C++17 structured bindings.
 *  3) DSURollback: union by size, no path compression, history stack of
 *     (a, old sz[a], b), cmp = component count. Unlike DSU_Rollback.cpp, a
 *     failed merge pushes NOTHING: call roll_back() only for merges that
 *     returned true.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Connectivity, Kruskal MST, cycle detection (variant 1).
 *  - Online bipartiteness / "enemy of my enemy" grouping (variant 2).
 *  - Offline dynamic connectivity with segment tree over time, CSES "Dynamic
 *    Connectivity", Codeforces EDU DSU step 3 (variant 3).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Variant 1 always hangs b under a: useful when direction matters (e.g.
 *    "next unused index" with merge(i + 1, i)), but for general use prefer
 *    DSU.cpp which adds union by size.
 *  - Variant 3 batches: record history.size() before a batch and roll back
 *    until the size returns to it.
 *  - Variant 2: is_bip is valid only at a root (is_bip[find(x).first]) and is
 *    sticky: once an odd cycle appears the component stays non-bipartite.
 *  - Variant 3: roll_back copies the top record before popping it; keep it a
 *    copy (a reference to history.top() would dangle after pop).
 *  - Variant 3: never add path compression, it breaks the undo logic.
 *  - On a pre-C++17 compiler replace the structured bindings with
 *    .first / .second and get<0..2>, as DSU_Bipartite.cpp does.
 *
 * ============================================================================
 */

struct DSU {
    vector<int> p;
    
    DSU(int n){
        p.resize(n);
        for(int i = 0; i < n; i ++){
            p[i] = i;
        }
    }

    int find(int a){
        return p[a] == a ? a : p[a] = find(p[a]);
    }

    bool merge(int a , int b){
        a = find(a);
        b = find(b);
        if(a == b) 
            return 0;
        p[b] = a;
        return 1; 
    }
};
// ----------------------------------------------------------------------
//                 Bipartite
struct DSUBipartite {
    vector<pair<int,int>> p;
    vector<int> is_bip;
    
    DSUBipartite(int n){
        p.resize(n);
        is_bip.resize(n);
        for(int i = 0; i < n; i ++){
            p[i] = {i , 0};
            is_bip[i] = 1;
        }
    }

    pair<int,int> find(int x){
        auto [a , d] = p[x];
        if(a != x){
            auto [b , d2] = find(a);
            p[x] = {b , d ^ d2};
        }
        return p[x];
    }

    bool merge(int x , int y){
        auto [a , d] = find(x);
        auto [b , d2] = find(y);
        if(a == b){
            if(d == d2) is_bip[a] = 0;
            return is_bip[a];
        }
        p[b] = {a , 1 ^ d ^ d2};
        is_bip[a] &= is_bip[b];
        return is_bip[a];
    }
};
// ------------------------------------------------------
//                 Rollback
struct DSURollback {
    vector<int> p , sz;
    stack<tuple<int,int,int>> history;
    int cmp;

    DSURollback(int n){
        p.resize(n);
        sz.resize(n);
        cmp = n;
        for(int i = 0; i < n; i ++){
            p[i] = i;
            sz[i] = 1;
        }
    }

    int find(int a){
        return p[a] == a ? a : find(p[a]);
    }

    bool merge(int a , int b){
        a = find(a);
        b = find(b);
        if(a == b) 
            return 0;
        
        if(sz[a] < sz[b])
            swap(a , b);
        history.push({a, sz[a] , b});
        cmp --;
        sz[a] += sz[b];
        p[b] = a;
        return 1;
    }

    void roll_back(){
        assert(history.size() > 0);
        auto [a , sza , b] = history.top();
        history.pop();
        sz[a] = sza;
        p[b] = b;
        cmp ++;
    }
};
// ----------------------------------------------------------------
