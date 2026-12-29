# 14. Offline dynamic connectivity and parallel binary search

**Goal:** Given 'add and delete, answer offline', you code the time segment tree using your own DSU_Rollback.cpp.

**Sheet:** [dynamic_connectivity_problem](https://youkn0wwho.academy/topic-list/dynamic_connectivity_problem), [parallel_binary_search](https://youkn0wwho.academy/topic-list/parallel_binary_search)  
**Read more:** [Deletion in O(T(n) log n)](https://cp-algorithms.com/data_structures/deleting_in_log_n.html); [Parallel binary search](https://codeforces.com/blog/entry/45578)  
**In the plan:** week 7 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- Items are added and removed, all queries are known in advance, and your structure supports adding but not deleting.
- Each query asks "at which moment does the condition first hold", and all queries share one timeline.

## Ideas
1. **Lifetime intervals.** Turn "added at l, removed at r" into the interval [l, r). Place it on O(log q) nodes of a segment tree over time.
2. **DFS with rollback.** Walk the tree: apply the node's items on entry and undo them on exit. Each leaf sees exactly the items alive at that time.
3. **What can be rolled back.** DSU with union by size, a knapsack array (copied per level), a bitset, a linear basis, a Li Chao tree with saved changes.
4. **No path compression.** It changes many parents and breaks the undo. Union by size alone gives O(log n) for each find.
5. **Parity DSU.** Store the XOR to the parent for bipartite checks. When a node creates an odd cycle, the whole subtree answers "NO"; return at once.
6. **Keep an aggregate.** Maintain a global value (number of components, sum of rows * columns) and save the old value on the stack.
7. **Knapsack over time.** Adding an item is O(K) and removing is hard. With the tree: O(q log q * K) in total, with one array per depth.
8. **Reachable sums.** Range additions where you choose a subset: a bitset per depth. OR the leaf bitsets for the final answer.
9. **Cells as edges.** A point (x, y) is an edge between row x and column y. The closure of "three corners give the fourth" fills rows * columns in each component.
10. **Parallel binary search.** Every query keeps [lo, hi]. In each round sort queries by mid, replay the timeline once, and halve. About log rounds.
11. **Alternative to parallel search.** For "when do u and v become connected", merge query sets small-to-large, or use the Kruskal reconstruction tree in O(log n).
12. **Persistent alternative.** "k-th in a range" style checks: replace the replay by a persistent segment tree and use an ordinary binary search per query, online.

## Skeleton
```cpp
struct RollbackDSU {
    vector<int> p, sz; vector<int> st; int comps;
    RollbackDSU(int n) : p(n), sz(n, 1), comps(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) x = p[x]; return x; }
    void unite(int a, int b) {
        a = find(a); b = find(b); if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b]; st.push_back(b); comps--;
    }
    void rollback(size_t to) { while (st.size() > to) { int b = st.back(); st.pop_back(); sz[p[b]] -= sz[b]; p[b] = b; comps++; } }
};
struct OfflineConnectivity {                    // times 0..q-1
    int q; vector<vector<pair<int,int>>> t; RollbackDSU d;
    OfflineConnectivity(int n, int q) : q(q), t(4 * q), d(n) {}
    void addEdge(int l, int r, pair<int,int> e) { if (l < r) add(1, 0, q, l, r, e); }     // alive in [l, r)
    template <class F> void run(F leaf) { go(1, 0, q, leaf); }                           // leaf(time, dsu)
  private:
    void add(int v, int a, int b, int l, int r, pair<int,int> e) {
        if (r <= a || b <= l) return;
        if (l <= a && b <= r) { t[v].push_back(e); return; }
        int m = (a + b) / 2; add(2 * v, a, m, l, r, e); add(2 * v + 1, m, b, l, r, e);
    }
    template <class F> void go(int v, int a, int b, F &leaf) {
        size_t s = d.st.size();
        for (auto &e : t[v]) d.unite(e.first, e.second);
        if (b - a == 1) leaf(a, d); else { int m = (a + b) / 2; go(2 * v, a, m, leaf); go(2 * v + 1, m, b, leaf); }
        d.rollback(s);
    }
};
```
Library version: [DSU_Rollback.cpp](../02-Data-Structures/DSU/DSU_Rollback.cpp).

## Pitfalls
- Edges never removed live until q. Close them at the end.
- Store edges as (min, max) in the map, or removals will not find them.
- Half-open against closed intervals: choose one and use it everywhere.
- Parallel binary search: reset the structure each round, and handle "never happens" with hi = q.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [New Roads Queries](https://cses.fi/problemset/task/2101) (CSES)
   <details><summary>Hint</summary>Ideas 10 and 11. Solve it with one and describe the other.</details>
2. [981E Addition on Segments](https://codeforces.com/contest/981/problem/E) (2200)
   <details><summary>Hint</summary>Idea 8.</details>
3. [813F Bipartite Checking](https://codeforces.com/contest/813/problem/F) (2500)
   <details><summary>Hint</summary>Idea 5.</details>
4. [1140F Extending Set of Points](https://codeforces.com/contest/1140/problem/F) (2600)
   <details><summary>Hint</summary>Idea 9.</details>
5. [601E A Museum Robbery](https://codeforces.com/contest/601/problem/E) (2800)
   <details><summary>Hint</summary>Idea 7.</details>

## Check yourself
- Say what one stack entry must contain for DSU, parity DSU and an aggregate.
- Compute the complexity for q = 1e5 with DSU, and for q = 3e4 with knapsack K = 1e3.
- When is a Kruskal reconstruction tree better than parallel binary search?

**Add to your library:** your own tested version as `OfflineDynamicConnectivity.cpp`.

---
[Previous: CDQ divide and conquer](13-CDQ.md) | [All guides](README.md) | [Next: Convex hull trick and Li Chao tree](15-Convex-Hull-Trick.md)
