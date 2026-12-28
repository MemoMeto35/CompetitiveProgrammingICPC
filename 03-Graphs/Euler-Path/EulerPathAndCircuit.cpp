/*
 * ============================================================================
 *  ALGORITHM: Euler Path / Circuit (Hierholzer) - directed and undirected
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Finds a walk that uses every edge exactly once, or reports that none exists.
 *  Two full solve() functions, hassan_directed() and hassan_undirected():
 *  DIRECTED: needs in == out everywhere (circuit) or exactly one vertex with
 *    out - in == 1 (start) and one with in - out == 1 (end).
 *  UNDIRECTED: needs 0 or 2 odd-degree vertices; edges carry an id and a
 *    vis[] array so each edge is used once from either side.
 *  Hierholzer DFS with a per-vertex pointer idx[a], appending vertex and
 *  incoming edge id on exit, then reversing. O(N + M). Connectivity is checked
 *  at the end by comparing the walk length with m. Reads n, m and 1-indexed
 *  edges; prints "Yes" + vertex sequence + edge-id sequence, or "No".
 *  EulerWalk.cpp is the compact iterative function version (vertices only).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Mail Delivery" (undirected circuit), "Teleporters Path" (directed).
 *  - Library Checker "Eulerian Trail (Directed)" / "(Undirected)": the output
 *    format here matches those tasks.
 *  - CSES "De Bruijn Sequence": Euler circuit on the (n-1)-bit graph.
 *  - Codeforces 508D "Tanya and Password": rebuild a string from 3-grams.
 *  - Domino chaining / word chains: each piece is an edge between its two ends.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - The two versions have distinct names, so both can live in one file; call
 *    the one you need from main. Both use C++17 structured bindings.
 *  - To force a circuit, reject when start/end (or odd) lists are non-empty; to
 *    force a path from s to t, add a dummy edge t -> s and find a circuit.
 *  - If the start vertex is fixed by the problem (e.g. must start at 1), call
 *    dfs from it and additionally verify the degree conditions for that start.
 *  - Self-loops and multi-edges work: the undirected version relies on edge ids,
 *    never on (u, v) pairs.
 *  - The m == 0 branch prints a hard-coded answer for one judge's format;
 *    adjust it for other problems.
 *  - Recursion depth can reach M: with M ~ 1e6 this overflows the default
 *    stack. Use EulerWalk.cpp (explicit stack) or enlarge the stack.
 *  - In the directed lambda the structured binding `e` shadows the parameter
 *    `e` only inside the while body; the push after the loop uses the parameter.
 *
 * ============================================================================
 */

// Directed :
// you must check degrees | in , out dummy

void hassan_directed(){
    int n , m;
    cin >> n >> m;
    if(! m){
        cout << "Yes\n0\n\n";
        return;
    }
    vector<vector<pair<int,int>>> G(n);
    vector<int> in(n) , out(n);
    for(int i = 0; i < m; i ++){
        int a , b;
        cin >> a >> b;
        a -- , b --;
        G[a].push_back({b , i});
        out[a] ++ , in[b] ++;
    }
    vector<int> start , end;
    for(int i = 0; i < n; i ++){
        if(in[i] != out[i]){
            if(out[i] - in[i] == 1)
                start.push_back(i);
            else if(in[i] - out[i] == 1)
                end.push_back(i);
            else{
                cout << "No\n";
                return;
            }
        }
    }

    vector<int> V , E;
    vector<int> idx(n);

    function<void(int,int)> dfs = [&](int a , int e){
        while(idx[a] < G[a].size()){
            auto [b , e] = G[a][idx[a] ++];
            dfs(b , e);
        }
        V.push_back(a);
        if(e != -1)
            E.push_back(e);
    };

    if(start.size() == 1 && end.size() == 1)
        dfs(start[0] , -1);
    else if(!start.size() && !end.size()){
        for(int i = 0; i < n; i ++){
            if(G[i].size()){
                dfs(i , -1);
                break;
            }
        }
    }

    if(V.size() != m + 1){
        cout << "No\n";
        return;
    }

    cout << "Yes\n";
    reverse(V.begin() , V.end());
    reverse(E.begin() , E.end());
    for(auto &a : V)
        cout << a + 1 << ' ';
    cout << '\n';
    for(auto &a : E)
        cout << a + 1 << ' ';
    cout << '\n';
}
// --------------------------------------------------------------------
//   Undirected
void hassan_undirected(){
    int n , m;
    cin >> n >> m;
    if(! m){
        cout << "Yes\n0\n\n";
        return;
    }
    vector<vector<pair<int,int>>> G(n);
    vector<int> deg(n);
    for(int i = 0; i < m; i ++){
        int a , b;
        cin >> a >> b;
        a -- , b --;
        G[a].push_back({b , i});
        G[b].push_back({a , i});
        deg[a] ++;
        deg[b] ++;
    }

    vector<int> V , E , idx(n) , vis(m);
    function<void(int,int)> dfs = [&](int a , int e){
        while(1){
            if(idx[a] == deg[a])
                break;
            auto &[b , i] = G[a][idx[a]];
            idx[a] ++;
            if(vis[i])
                continue;
            vis[i] = 1;
            dfs(b , i);
        }
        V.push_back(a);
        if(e != -1)
            E.push_back(e);
    };

    vector<int> odd;
    for(int i = 0; i < n; i ++){
        if(deg[i] & 1)
            odd.push_back(i);
    }
    if(odd.size() == 2)
        dfs(odd[0] , -1);
    else if(! odd.size()){
        for(int i = 0; i < n; i ++){
            if(deg[i]){
                dfs(i , -1);
                break;
            }
        }
    }

    if(E.size() != m){
        cout << "No\n";
        return;
    }
    cout << "Yes\n";
    reverse(V.begin() , V.end());
    reverse(E.begin() , E.end());
    for(auto &a : {V , E}){
        for(auto &b : a)
            cout << b + 1 << " ";
        cout << '\n';
    }
}
