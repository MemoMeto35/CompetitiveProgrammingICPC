/*
 * ============================================================================
 *  ALGORITHM: Push-Relabel Maximum Flow (highest-label selection, matrix form)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Computes maximum flow without augmenting paths: the source floods its
 *  neighbours, vertices with excess push "downhill" along admissible edges
 *  (height[u] == height[v] + 1) and are relabelled (raised) when stuck, until
 *  all excess sits in the sink. Always processing the highest active vertices
 *  gives O(V^3) here (adjacency matrix), versus O(V^2 * E) for generic order.
 *  Usage (0-indexed, GLOBAL state): set n, fill capacity as an n x n matrix of
 *  ll (capacity[u][v] += c for each edge), call max_flow(s, t). flow, height
 *  and excess are (re)initialised inside. Requires `ll` = long long.
 *  Memory is O(V^2), so it suits dense graphs with V up to a few thousand.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Max flow on dense graphs where Dinic's edge count hurts
 *    (CSES "Download Speed" fits easily).
 *  - Minimum cut on dense networks (project selection, closure).
 *  - Bipartite matching on dense bipartite graphs.
 *  - Flow tasks with tiny V and many parallel edges (merge them in the matrix).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Parallel edges: accumulate with capacity[u][v] += c. Undirected edges:
 *    add c to both capacity[u][v] and capacity[v][u].
 *  - Flow on an edge afterwards is flow[u][v] (positive direction only).
 *  - Min cut: the vertices that can still reach t in the residual graph form
 *    the sink side (run a reverse BFS on capacity - flow > 0); do not use
 *    reachability from s, since this routine returns a preflow whose leftover
 *    excess has not necessarily been sent back to the source.
 *  - For sparse graphs switch to adjacency lists or just use Dinic.cpp.
 *  - Speed-ups if needed: gap heuristic and global relabelling.
 *  - Pitfalls: excess[s] starts at inf = 1e18, so keep the sum of capacities
 *    out of s far below that; everything is global, so reassign `capacity`
 *    between test cases.
 *
 * ============================================================================
 */

// this optimized version: O(V ^ 3)
// Generic version: O(V^2 * E)
/* Think of water being poured into the source: The source is very tall (height = n).
Water flows downhill (pushes). If water gets stuck in a pool (excess with no downhill edges), 
we "raise the terrain" under it (relabel) so it can continue flowing.
Eventually all excess reaches the sink, giving the maximum flow.
*/
const ll inf = 1e18;

int n; // Number of nodes
vector<vector<ll>> capacity, flow; // Capacity and flow matrices
vector<ll> height, excess; // Height and excess flow vectors

void push(int u, int v) {
    ll d = min(excess[u], capacity[u][v] - flow[u][v]);
    flow[u][v] += d;
    flow[v][u] -= d;
    excess[u] -= d;
    excess[v] += d;
}

void relabel(int u) {
    ll d = inf;
    for (int i = 0; i < n; i++) {
        if (capacity[u][i] - flow[u][i] > 0)
            d = min(d, height[i]);
    }
    if (d < inf)
        height[u] = d + 1;
}

vector<int> find_max_height_vertices(int s, int t) {
    vector<int> max_height;
    for (int i = 0; i < n; i++) {
        if (i != s && i != t && excess[i] > 0) {
            if (!max_height.empty() && height[i] > height[max_height[0]])
                max_height.clear();
            if (max_height.empty() || height[i] == height[max_height[0]])
                max_height.push_back(i);
        }
    }
    return max_height;
}

ll max_flow(int s, int t) {
    // Initialize
    height.assign(n, 0);
    height[s] = n;
    flow.assign(n, vector<ll>(n, 0));
    excess.assign(n, 0);
    excess[s] = inf;
    for (int i = 0; i < n; i++) {
        if (i != s)
            push(s, i);
    }

    // Process vertices with excess flow
    vector<int> current;
    while (!(current = find_max_height_vertices(s, t)).empty()) {
        for (int i : current) {
            bool pushed = false;
            for (int j = 0; j < n && excess[i]; j++) {
                if (capacity[i][j] - flow[i][j] > 0 && height[i] == height[j] + 1) {
                    push(i, j);
                    pushed = true;
                }
            }
            if (!pushed) {
                relabel(i);
                break;
            }
        }
    }

    // Return total flow to the sink
    return excess[t];
}
