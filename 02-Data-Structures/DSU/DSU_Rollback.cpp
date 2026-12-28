/*
 * ============================================================================
 *  ALGORITHM: DSU with Rollback (undo last merge, no path compression)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Union-Find that can undo merges in LIFO order. It uses union by size only
 *  (NO path compression, so the structure can be restored exactly): find and
 *  merge are O(log n), roll_back is O(1). Every merge call pushes one record
 *  on the stack: {a, b} for a real union or {-1, -1} for a no-op, so one
 *  roll_back() always undoes exactly one merge() call. "cmp" is the current
 *  number of components. 0-indexed, DSU d(n). Differs from DSU.cpp by the undo
 *  stack and the missing path compression.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Offline dynamic connectivity: edges added AND removed, solved by
 *    "segment tree over time" + DFS with rollback (CSES "Dynamic
 *    Connectivity", Codeforces EDU DSU step 3).
 *  - Divide and conquer over queries / over edge weights where a set of
 *    edges is applied temporarily.
 *  - Mo's algorithm with rollback (add-only Mo) for connectivity in ranges.
 *  - Persistent-like "checkpoint and restore" queries (EDU "DSU with rollback").
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Undo a whole batch: remember "int snap = d.st.size()" before the batch
 *    and call roll_back() while d.st.size() > snap.
 *  - Never add path compression here: it breaks the undo logic.
 *  - Extra per-component data (sum, max, bipartite parity): save the old
 *    value in the stack record (widen array<int,2>) and restore in roll_back.
 *  - For parity / bipartite rollback keep "parity to parent" per node and
 *    compute the parity by walking up in find.
 *  - If you only undo successful merges, drop the {-1,-1} push; but then
 *    callers must track which merges succeeded (compare DSU_WithExtras.cpp).
 *  - roll_back asserts the stack is non-empty; an extra undo aborts the run.
 *
 * ============================================================================
 */

struct DSU {
    vector<int> p , sz;
    stack<array<int, 2>> st;
    int cmp;
    
    DSU(int n){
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
        if(a == b){
            st.push({-1, -1});
            return 0;
        } 
        if(sz[a] < sz[b])
            swap(a , b);
        st.push({a, b});
        cmp--;
        sz[a]+=sz[b];
        p[b] = a;
        return 1; 
    }

    void roll_back(){
        assert(st.size() > 0);
        auto u = st.top();
        int a = u[0], b = u[1];
        st.pop();
        if(a==-1) return;
        sz[a] -= sz[b];
        p[b] = b;
        cmp ++;
    }
};
