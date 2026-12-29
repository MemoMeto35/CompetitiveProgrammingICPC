# 04. Rerooting and subtree knapsack

**Goal:** You can turn any 'answer for root 1' tree DP into 'answer for every root' without looking anything up.

**Sheet:** [rerooting_technique](https://youkn0wwho.academy/topic-list/rerooting_technique), [combining_subtrees_technique](https://youkn0wwho.academy/topic-list/combining_subtrees_technique)  
**Read more:** [Solving for all roots](https://usaco.guide/gold/all-roots?lang=cpp); [Combining subtrees](https://usaco.guide/adv/comb-sub?lang=cpp)  
**In the plan:** week 2 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- The statement asks for a value for every vertex as root, or for the best root.
- You choose a set of k vertices in a tree with a cost per edge.
- The sum of k or n is at most 5000 with a tree: this is subtree knapsack.

## Ideas
1. **Solve for one root first.** Define `down[v]` from the children only. Rerooting works when `down[v]` is a merge of independent child contributions.
2. **Move the root across one edge.** `up[c]` = everything outside c's subtree, seen from c. It is the merge of `up[v]` and all other children of v, lifted across the edge.
3. **Invertible merge.** With a sum or XOR, remove a child's part by subtracting it. With a sum of distances: `ans[c] = ans[v] + (n - sz[c]) - sz[c]`.
4. **Non-invertible merge.** With max, gcd, or a product modulo p that may hit 0, use prefix and suffix merges over the children.
5. **Top two values.** For max merges, storing the best and second-best child replaces the prefix and suffix arrays.
6. **Contribution per edge.** Many "all roots" sums split into edges: the edge's term depends only on which side the root is on.
7. **Subtree knapsack is O(n^2).** Merging child sizes a and b costs a * b, and each pair of vertices meets exactly once, at its LCA. With sizes capped at k it is O(nk).
8. **State: how many are chosen inside, plus a flag.** Typical flags are "v is taken" or "a discount is active on the path to v".
9. **Cross-edge formula.** With j chosen inside the subtree and K in total, the edge is used `j * (K - j)` times for the sum of pairwise distances.
10. **State by nearest chosen depth.** For "chosen vertices at distance more than k", use `dp[v][d]`, where d is the distance to the nearest chosen vertex.
11. **Root change through the Euler tour.** The subtree of v under root r is one of three things: the whole tree (v = r), the normal range, or the complement of the range of the child of v that contains r.
12. **Verify a labelling by hash.** Distances from a root form a multiset. Reroot the sum of B^distance: moving down one level multiplies by B.

## Skeleton: rerooting with any associative merge
```cpp
// merge(a, b): combine two child results, with neutral element `id`.
// lift(x, from, to): result x of the part hanging at `from`, seen from its neighbour `to`.
// addVertex(x, v): add vertex v itself to the merged neighbours.
template <class T, class M, class L, class A>
vector<T> reroot(const vector<vector<int>> &g, T id, M merge, L lift, A addVertex) {
    int n = g.size(); vector<int> par(n, -1), ord; ord.reserve(n); ord.push_back(0);
    for (int i = 0; i < (int)ord.size(); i++) for (int u : g[ord[i]]) if (u != par[ord[i]]) { par[u] = ord[i]; ord.push_back(u); }
    vector<T> down(n, id), up(n, id), ans(n, id);     // up[v] is already lifted to v
    for (int i = n - 1; i >= 0; i--) {
        int v = ord[i]; T cur = id;
        for (int u : g[v]) if (u != par[v]) cur = merge(cur, lift(down[u], u, v));
        down[v] = addVertex(cur, v);
    }
    for (int v : ord) {
        int k = g[v].size(); vector<T> pre(k + 1, id), suf(k + 1, id);
        auto val = [&](int i) { int u = g[v][i]; return u == par[v] ? up[v] : lift(down[u], u, v); };
        for (int i = 0; i < k; i++) pre[i + 1] = merge(pre[i], val(i));
        for (int i = k - 1; i >= 0; i--) suf[i] = merge(val(i), suf[i + 1]);
        ans[v] = addVertex(pre[k], v);
        for (int i = 0; i < k; i++) { int u = g[v][i]; if (u != par[v]) up[u] = lift(addVertex(merge(pre[i], suf[i + 1]), v), v, u); }
    }
    return ans;
}
```

## Pitfalls
- Dividing by a child's value modulo p fails when that value is 0. Use prefix and suffix merges.
- In the knapsack, loop only up to the current subtree sizes. Looping up to n every time gives O(n^3).
- Copy the parent's array before overwriting it while merging.
- Initialise impossible states to -infinity, not 0.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [1882D Tree XOR](https://codeforces.com/contest/1882/problem/D) (1900)
   <details><summary>Hint</summary>Ideas 3 and 6. What does one edge cost, and how does it depend on the root?</details>
2. [1187E Tree Painting](https://codeforces.com/contest/1187/problem/E) (2100)
   <details><summary>Hint</summary>Ideas 2 and 3. Write the total score as a sum of subtree sizes.</details>
3. [1249F Maximum Weight Subset](https://codeforces.com/contest/1249/problem/F) (2200)
   <details><summary>Hint</summary>Idea 10.</details>
4. [1794E Labeling the Tree with Distances](https://codeforces.com/contest/1794/problem/E) (2400)
   <details><summary>Hint</summary>Idea 12.</details>
5. [1778E The Tree Has Fallen!](https://codeforces.com/contest/1778/problem/E) (2500)
   <details><summary>Hint</summary>Idea 11, together with a XOR basis (guide 23) for each subtree or Euler range.</details>

## Check yourself
- Derive the sum-of-distances formula and code it in 5 minutes.
- Prove the O(n^2) bound for subtree knapsack.
- Say what `lift` and `addVertex` are for "longest path starting at v".

**Add to your library:** your own tested version as `Rerooting.cpp`.

---
[Previous: Bitmask DP and SOS DP](03-Bitmask-and-SOS-DP.md) | [All guides](README.md) | [Next: Kruskal reconstruction tree and offline MST](05-Kruskal-Reconstruction-Tree.md)
