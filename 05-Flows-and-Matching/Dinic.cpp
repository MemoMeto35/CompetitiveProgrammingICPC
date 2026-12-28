/*
 * ============================================================================
 *  ALGORITHM: Dinic's Maximum Flow (BFS level graph + blocking flow DFS)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Computes the maximum s-t flow. Each phase builds a BFS level graph and then
 *  pushes a blocking flow with DFS using the current-edge pointer ptr[].
 *  Complexity O(V^2 * E) in general, O(E * sqrt(V)) on unit/bipartite networks.
 *  Usage (0-indexed nodes): Dinic d(n, s, t); d.add_edge(v, u, cap) adds a
 *  directed edge v -> u (plus its zero-capacity reverse at index id ^ 1);
 *  long long f = d.flow(). Capacities and flows are long long, flow_inf = 1e18.
 *  After flow(), edges[i].flow holds the flow on edge i (even i = original
 *  edges in insertion order) and level[v] != -1 marks the source side of a
 *  minimum cut.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Plain max flow: CSES "Download Speed".
 *  - Minimum cut and listing cut edges: CSES "Police Chase".
 *  - Bipartite matching via flow: CSES "School Dance".
 *  - Edge-disjoint paths: CSES "Distinct Routes".
 *  - Project selection / closure problems, image segmentation style min cuts.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Undirected edge: call add_edge(v, u, c) and add_edge(u, v, c), or give
 *    the reverse edge capacity c as well.
 *  - Min cut: after flow(), nodes with level[v] != -1 are reachable from s in
 *    the residual graph; original edges from reachable to unreachable nodes
 *    form the cut.
 *  - Vertex capacities: split v into v_in -> v_out with that capacity.
 *  - Lower bounds / circulation: add a super source and sink with the usual
 *    demand transformation, then run this unchanged.
 *  - Recover matchings or paths by scanning even-indexed edges with flow > 0.
 *  - To reuse the same network, reset every edges[i].flow to 0.
 *  - Pitfalls: summing several "infinite" capacities near 1e18 can overflow, so
 *    use a smaller INF for modelling edges; dfs returns after ONE augmenting
 *    path per call (fine, but a multi-push DFS is faster on dense graphs);
 *    recursion depth is at most V.
 *
 * ============================================================================
 */

// In the general case, Dinic’s runs in O(V²·E).
// With unit capacities, it improves to O(min(V^(2/3), E^(1/2))·E).
// For bipartite matching, it runs in O(√V · E).
struct FlowEdge {
    int v, u;
    long long cap, flow = 0;
    FlowEdge(int v, int u, long long cap) : v(v), u(u), cap(cap) {}
};
const long long flow_inf = 1e18;
struct Dinic {
    vector<FlowEdge> edges;
    vector<vector<int>> adj;
    int n, m = 0;
    int s, t;
    vector<int> level, ptr;
    queue<int> q;

    Dinic(int n, int s, int t) : n(n), s(s), t(t) {
        adj.resize(n);
        level.resize(n);
        ptr.resize(n);
    }

    void add_edge(int v, int u, long long cap) {
        edges.emplace_back(v, u, cap);
        edges.emplace_back(u, v, 0);
        adj[v].push_back(m);
        adj[u].push_back(m + 1);
        m += 2;
    }

    bool bfs() {
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int id : adj[v]) {
                if (edges[id].cap == edges[id].flow)
                    continue;
                if (level[edges[id].u] != -1)
                    continue;
                level[edges[id].u] = level[v] + 1;
                q.push(edges[id].u);
            }
        }
        return level[t] != -1;
    }

    long long dfs(int v, long long pushed) {
        if (pushed == 0)
            return 0;
        if (v == t)
            return pushed;
        for (int& cid = ptr[v]; cid < (int)adj[v].size(); cid++) {
            int id = adj[v][cid];
            int u = edges[id].u;
            if (level[v] + 1 != level[u])
                continue;
            long long tr = dfs(u, min(pushed, edges[id].cap - edges[id].flow));
            if (tr == 0)
                continue;
            edges[id].flow += tr;
            edges[id ^ 1].flow -= tr;
            return tr;
        }
        return 0;
    }

    long long flow() {
        long long f = 0;
        while (true) {
            fill(level.begin(), level.end(), -1);
            level[s] = 0;
            q.push(s);
            if (!bfs())
                break;
            fill(ptr.begin(), ptr.end(), 0);
            while (long long pushed = dfs(s, flow_inf)) {
                f += pushed;
            }
        }
        return f;
    }
};
