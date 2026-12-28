/*
 * ============================================================================
 *  ALGORITHM: Bridge Tree (2-edge-CC) + Biconnected Components / Block-Cut Tree
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Two inline snippets (paste into main; input is read 1-indexed and shifted to
 *  0-indexed), both one low-link DFS, O(N + M):
 *  PART 1 - bridges: when low[b] <= id[a] the tree edge a-b is not a bridge and
 *    the endpoints are merged in a DSU (needs an external `DSU` with find and
 *    merge). Afterwards id[v] = compressed component 0..k-1, C[c] = vertices of
 *    the component, G2 = bridge tree (each bridge stored in both directions).
 *  PART 2 - articulation points: is_art[v], cmp = list of vertex-biconnected
 *    components (blocks, popped from a stack when low[b] >= id[a]), and G2 =
 *    block-cut tree: nodes 0..(#art - 1) are the cut vertices, then one node
 *    per block; id[v] is the tree node of v.
 *  Bridges.cpp is the struct version of PART 1 (no DSU, keyed by root vertex).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Necessary Roads" / "Necessary Cities".
 *  - CSES "Forbidden Cities": can you go a -> b avoiding c (block-cut tree + LCA).
 *  - Library Checker "Two-Edge-Connected Components", "Biconnected Components".
 *  - Codeforces 1000E "We Need More Bosses" (bridge tree diameter).
 *  - Cactus problems: every block of size > 2 is a simple cycle, so DP over the
 *    block-cut tree solves cactus DP / counting tasks.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - "A component is a cycle if size != 1" holds only for cactus-like graphs;
 *    in general a 2-edge-CC of size > 1 just has no bridges.
 *  - PART 1 skips only one copy of the parent edge (multi-edge safe); PART 2
 *    skips every edge to the parent, which is right for vertex connectivity.
 *  - Both parts are inline snippets (no enclosing function) that reuse the
 *    names n, m, G, id, low, dfs, G2: paste ONE of them inside your solve().
 *  - PART 2: an isolated vertex becomes its own block of size 1 in cmp.
 *  - PART 2: G2 is allocated with 2 * n slots because the block-cut tree has
 *    #art + #blocks nodes (up to 2N - 3 on a path); only the first k (final
 *    value of k) are real tree nodes.
 *  - Hang weights on the tree: w = 1 for cut nodes, block size for block nodes,
 *    then subtree sums answer "pairs disconnected if v is removed".
 *  - Recursive std::function DFS: slow-ish and deep; watch the stack on 1e5+.
 *
 * ============================================================================
 */

// PART 1: bridges + 2-edge-connected components + bridge tree
// (inline snippet: paste inside a function; needs an external DSU)
// a component is a cycle if size != 1 (only when the graph is a cactus)

    int n , m;
    cin >> n >> m;
    vector<vector<int>> G(n);
    for(int i = 0; i < m; i ++){
        int a , b;
        cin >> a >> b;
        a -- , b --;
        G[a].push_back(b);
        G[b].push_back(a);
    }

    vector<int> low(n) , vis(n) , id(n);
    int timer = -1;
    DSU d(n);

    function<void(int,int)> dfs = [&](int a , int p){
        vis[a] = 1;
        low[a] = id[a] = ++timer;
        bool parent_skipped = 0;

        for(auto &b : G[a]){
            if(b == p && !parent_skipped){
                parent_skipped = 1;
                continue;
            }
            if(! vis[b]){
                dfs(b , a);
                low[a] = min(low[a] , low[b]);
                if(low[b] <= id[a])
                    d.merge(a , b);
                // else bridge
            }
            else{
                low[a] = min(low[a] , id[b]);
            }
        }
    };
    for(int a = 0; a < n; a ++){
        if(! vis[a])
            dfs(a , -1);
    }

    int k = 0;
    for(int i = 0; i < n; i ++){
        if(d.find(i) == i)
            id[i] = k ++;
    }
    vector<vector<int>> C(k);
    for(int i = 0; i < n; i ++){
        id[i] = id[d.find(i)];
        C[id[i]].push_back(i);
    }

    vector<vector<int>> G2(k);
    for(int a = 0; a < n; a ++){
        for(auto &b : G[a]){
            if(id[a] != id[b]){
                G2[id[a]].push_back(id[b]);
            }
        }
    }

// --------------------------------------------------------------------
// PART 2 (separate snippet, do not paste together with PART 1):
// Articulation points
// if a component size > 2, it is a cycle (simple if the graph is Cactus)

    int n , m;
    cin >> n >> m;
    vector<vector<int>> G(n);
    for(int i = 0; i < m; i ++){
        int a , b;
        cin >> a >> b;
        a -- , b --;
        G[a].push_back(b);
        G[b].push_back(a);
    }

    vector<int> id(n , -1) , low(n) , is_art(n);
    int timer = -1;
    stack<int> st;
    vector<vector<int>> cmp;

    function<void(int,int)> dfs = [&](int a , int p){
        id[a] = low[a] = ++timer;
        st.push(a);
        int childs = 0;

        for(auto &b : G[a]){
            if(b == p)
                continue;
            if(id[b] == -1){
                childs ++;
                dfs(b , a);
                low[a] = min(low[a] , low[b]);
                if(low[b] >= id[a]){
                    is_art[a] = ((p == -1 && childs > 1) || (p != -1));
                    cmp.emplace_back();
                    cmp.back().push_back(a);
                    while(1){
                        int c = st.top();
                        st.pop();
                        cmp.back().push_back(c);
                        if(b == c)
                            break;
                    }
                }
            }
            else
                low[a] = min(low[a] , id[b]);
        }
    };

    for(int i = 0; i < n; i ++)
        if(id[i] == -1){
            if(G[i].size())
                dfs(i , -1);
            else
                cmp.push_back({i});
        }


    int k = 0;
    for(int i = 0; i < n; i ++){
        if(is_art[i])
            id[i] = k ++;
    }

    vector<vector<int>> G2(2 * n); // #art + #blocks nodes, can exceed n (path: 2n - 3)
    for(auto &c : cmp){
        for(auto &a : c){
            if(!is_art[a])
                id[a] = k;
            else{
                G2[id[a]].push_back(k);
                G2[k].push_back(id[a]);
            }
        }
        k ++;
    }
    
    // for(auto &a : cmp){
    //     for(auto &b : a){
    //         cout << b + 1 << " ";
    //     }
    //     cout << '\n';
    // }
    // cout << '\n';

    // for(int i = 0; i < n; i ++){
    //     cout << id[i] + 1 << '\n';
    // }

    // for(int i = 0; i < n; i ++){
    //     cout << i + 1 << " :\n";
    //     for(auto &b : G2[i])
    //         cout << b + 1 << " ";
    //     cout << '\n';
    // }
