/*
 * ============================================================================
 *  ALGORITHM: Min-Cost Max-Flow (successive shortest paths with SPFA + SLF)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Finds a maximum flow of minimum total cost. Repeatedly finds a cheapest
 *  augmenting path in the residual graph with a deque-based SPFA (handles the
 *  negative costs of reverse edges; small-label-first heuristic) and pushes the
 *  bottleneck along it. Worst case O(F * V * E), usually far faster.
 *  Usage: MCMF g(n) allocates nodes 0..n (so both 0- and 1-indexing work);
 *  g.addEdge(u, v, cap, cost) adds a directed edge; auto [flow, cost] =
 *  g.minCostMaxFlow(src, sink). Capacities/flow are int, costs are ll (needs
 *  `typedef long long ll`). The file defines the macro sz(x).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Weighted bipartite assignment: CSES "Task Assignment".
 *  - Send exactly K units as cheaply as possible: CSES "Parcel Delivery".
 *  - K edge-disjoint paths with minimum total length; CSES "Grid Puzzle II"
 *    style grid selection with costs.
 *  - Transportation / scheduling models with convex costs (split edges).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Exactly K units: add a super source edge S -> src with capacity K and
 *    cost 0, then check that the returned flow equals K.
 *  - Min cost for ANY flow amount (not necessarily max): stop augmenting when
 *    the path cost dis[sink] becomes >= 0 (add that check after spfa).
 *  - Maximise profit: negate costs (the initial graph must then have no
 *    negative cycle) and negate the answer.
 *  - Convex cost per unit on an edge: add parallel unit edges with increasing
 *    costs.
 *  - Recover the assignment: edges with e.flow > 0 and e.cap > 0 in adj[u].
 *  - Pitfalls: negative cycles in the input are not supported; distances start
 *    at 1e17, so keep path costs well below that; flow is int (cap up to ~1e9).
 *  - Self loops addEdge(u, u, ...) are stored with correct backEdge indices;
 *    they never lie on a shortest path, so they simply carry no flow.
 *
 * ============================================================================
 */

#define sz(x) (int)x.size()
struct MCMF {
    struct edge {
        int to, cap, flow;
        ll cost;
        int backEdge;
    };

    int n, src, sink;
    vector<vector<edge>> adj;
    vector<int> state, par, from_edge;
    vector<ll> dis;

    MCMF(int n) : n(n), adj(n + 1), state(n + 1), par(n + 1), from_edge(n + 1), dis(n + 1) {};

    void addEdge(int u, int v, int cap, ll cost) {
        adj[u].push_back({v, cap, 0, cost, sz(adj[v]) + (u == v)});
        adj[v].push_back({u, 0, 0, -cost, sz(adj[u]) - 1});
    }

    pair<int, ll> spfa() {
        for(int i = 0; i <= n; i++) {
            state[i] = 2; dis[i] = 1e17; par[i] = -1;
        }
        state[src] = 1; dis[src] = 0;
        deque<int> dq;
        dq.push_back(src);
        while(!dq.empty()) {
            int u = dq.front();
            dq.pop_front();
            state[u] = 0;
            for(int i = 0; i < sz(adj[u]); i++) {
                auto& e = adj[u][i];
                if(e.flow == e.cap || dis[e.to] <= dis[u] + e.cost)
                    continue;
                dis[e.to] = dis[u] + e.cost;
                par[e.to] = u;
                from_edge[e.to] = i;
                if(state[e.to] == 1) continue;
                if(!state[e.to] || (!dq.empty() && dis[dq.front()] > dis[e.to])) {
                    dq.push_front(e.to);
                }
                else {
                    dq.push_back(e.to);
                }
                state[e.to] = 1;
            }
        }

        if(dis[sink] == 1e17) return {0, 0};

        int flow = 1e9, cur = sink;
        ll cost = 0;
        while(cur != src) {
            flow = min(flow, adj[par[cur]][from_edge[cur]].cap - adj[par[cur]][from_edge[cur]].flow);
            cur = par[cur];
        }
        cur = sink;
        while(cur != src) {
            adj[par[cur]][from_edge[cur]].flow += flow;
            adj[cur][adj[par[cur]][from_edge[cur]].backEdge].flow -= flow;
            cost += adj[par[cur]][from_edge[cur]].cost * flow;
            cur = par[cur];
        }
        return make_pair(flow, cost);
    }

    pair<int, ll> minCostMaxFlow(int _src, int _sink) {
        src = _src; sink = _sink;
        int flow = 0;
        ll cost = 0;
        while(1) {
            auto z = spfa();
            int cur_flow = z.first;
            ll cur_cost = z.second;
            if(cur_flow == 0) break;
            flow += cur_flow;
            cost += cur_cost;
        }
        return {flow, cost};
    }
};
