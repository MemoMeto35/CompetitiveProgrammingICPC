# 10. Flow modelling, min cut and Konig

**Goal:** You model a choice problem as a cut on paper and only then open Dinic.cpp.

**Sheet:** [max_flow](https://youkn0wwho.academy/topic-list/max_flow), [maximum_closure_problem](https://youkn0wwho.academy/topic-list/maximum_closure_problem), [maximum_independent_set_in_bipartite_graphs](https://youkn0wwho.academy/topic-list/maximum_independent_set_in_bipartite_graphs)  
**Read more:** [Project selection](https://codeforces.com/blog/entry/101354); [Konig through min cut](https://codeforces.com/blog/entry/105697)  
**In the plan:** week 5 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- Every item chooses one of two sides, and pairs of items cost something when they differ.
- You assign things with capacities, or need the largest set with no conflicts in a bipartite graph.
- Sizes are small for the time limit: up to a few thousand vertices, around 1e5 edges for unit graphs.

## Ideas
1. **Cut = choice.** Vertices on the S side chose A, on the T side chose B. Edge S->v is the price of v choosing B, edge v->T is the price of v choosing A.
2. **Project selection.** Take all positive profits, then subtract the min cut. Edges: S->project (profit), tool->T (cost), project->tool (infinite).
3. **Group bonus.** "If all of these pick A, gain w": add a node with S->node = w and infinite edges node->members. The bonus is lost when a member goes to T.
4. **Infinite edges are implications.** u->v infinite means "u on the S side forces v on the S side".
5. **Many levels per item.** For an item with values 0..H use a chain S->x1->x2->...->T; cutting the k-th edge means choosing value k. Infinite edges between chains encode "x <= y + c".
6. **Binary search on the flow.** "Each carries the same amount, maximise it": capacities become floor(c / x), then check whether the flow is at least the requirement.
7. **Split the vertices.** A vertex capacity becomes an edge v_in->v_out.
8. **Layers for time.** Use states (place, time), or precompute reachability by BFS and then run a matching.
9. **Konig.** In bipartite graphs the minimum vertex cover equals the maximum matching, and the maximum independent set is V minus the matching. To get the cover, start from unmatched left vertices, walk alternating paths, and take left-unvisited plus right-visited.
10. **Model values as edges.** If each value lies in one group on the left and one on the right, it is an edge between groups. Keeping values that do not share a group is a matching.
11. **Deletions in reverse.** When edges disappear, answer from the end so the matching only grows; each new edge needs one augmentation attempt.
12. **Hall's condition.** A perfect matching exists exactly when every left set has enough neighbours. For intervals, only contiguous sets need checking.
13. **Greedy replaces flow.** For nested or interval structure the min cut has a closed form or a DP over a few choices. Think of this when n is 1e5 or more.

## Skeleton
Your library has [Dinic.cpp](../05-Flows-and-Matching/Dinic.cpp), [HopcroftKarp.cpp](../05-Flows-and-Matching/HopcroftKarp.cpp) and [MinCostMaxFlow.cpp](../05-Flows-and-Matching/MinCostMaxFlow.cpp). For growing matchings, Kuhn is the simplest:
```cpp
struct Kuhn {                                    // left 0..n-1, right 0..m-1
    vector<vector<int>> g; vector<int> matchR, seen; int stamp = 0;
    Kuhn(int n, int m) : g(n), matchR(m, -1), seen(n, 0) {}
    bool dfs(int v) {
        if (seen[v] == stamp) return false;
        seen[v] = stamp;
        for (int u : g[v]) if (matchR[u] == -1 || dfs(matchR[u])) { matchR[u] = v; return true; }
        return false;
    }
    bool augment(int v) { stamp++; return dfs(v); }   // call once for each unmatched left vertex
};
```

## Pitfalls
- Infinity must exceed the sum of all finite capacities but must not overflow when added.
- State the meaning of the S side in one sentence before writing any edge. Most wrong models come from flipping one edge.
- Dinic is O(E sqrt V) on unit bipartite graphs, but can be slow on graphs with big capacities and long chains.
- For the cut itself, run a BFS from S in the residual graph; do not guess from saturated edges.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [653D Delivery Bears](https://codeforces.com/contest/653/problem/D) (2200)
   <details><summary>Hint</summary>Idea 6.</details>
2. [311E Biologist](https://codeforces.com/contest/311/problem/E) (2300)
   <details><summary>Hint</summary>Idea 3.</details>
3. [78E Evacuation](https://codeforces.com/contest/78/problem/E) (2300)
   <details><summary>Hint</summary>Idea 8. Compute the safe arrival pairs first.</details>
4. [1783F Double Sort II](https://codeforces.com/contest/1783/problem/F) (2500)
   <details><summary>Hint</summary>Idea 10. The cost is the number of values that must move.</details>
5. [1146G Zoning Restrictions](https://codeforces.com/contest/1146/problem/G) (2700)
   <details><summary>Hint</summary>Idea 5, or an interval DP by the tallest house (idea 13).</details>

## Check yourself
- Model: n people in two teams, w[i][j] lost if i and j are split, plus a personal preference cost.
- Extract a minimum vertex cover from a matching on paper.
- Explain why project selection never cuts an infinite edge.

---
[Previous: Hashing, randomness and interactive problems](09-Hashing-Randomness-Interactive.md) | [All guides](README.md) | [Next: Small-to-large and DSU on tree](11-Small-to-Large.md)
