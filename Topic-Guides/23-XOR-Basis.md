# 23. XOR basis

**Goal:** You use a basis on arrays, graphs and tree paths, including range queries offline and online.

**Sheet:** [basis_vector](https://youkn0wwho.academy/topic-list/basis_vector)  
**Read more:** [Linear basis extended](https://codeforces.com/blog/entry/98376); [XOR technique](https://codeforces.com/blog/entry/68953)  
**In the plan:** week 11 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- You choose a subset and take its XOR: maximum, k-th smallest, number of ways, reachable or not.
- A walk in a graph may repeat edges and the cost is an XOR.

## Ideas
1. **The basis is linear algebra over bits.** At most 60 vectors represent all XORs of any set of 60-bit numbers.
2. **Insert.** For each bit from high to low: if the bit is set and there is no basis vector for it, store and stop; otherwise XOR with it. Reaching 0 means "dependent".
3. **Number of subsets.** With n numbers and rank r, each reachable value comes from exactly 2^(n-r) subsets.
4. **Maximum and minimum.** Start from x and take each basis vector from high to low if it improves the result.
5. **k-th smallest.** Reduce so that each pivot bit appears in one vector only. Then the bits of k select the vectors.
6. **Paths in a graph.** Any walk from u to v equals one tree path XOR some cycles. Put `d[u] ^ w ^ d[v]` for each non-tree edge into the basis, then minimise `d[u] ^ d[v]`.
7. **Prefix basis with positions.** For each prefix r, store for every bit the vector with the latest possible index. A query (l, r) uses only vectors with index >= l: O(log) per query.
8. **Tree paths.** Apply idea 7 on root paths with depth instead of index. For a path query, merge the parts of u and v above their LCA.
9. **Merging.** Merging two bases costs 60 insertions of up to 60 steps each. That is fine in a segment tree with few queries, slow with many.
10. **Prefix XORs.** For "split the array so that no XOR of segments is 0", work with prefix XORs: the answer is their rank, or -1 if the total is 0.
11. **Ordering all values.** To visit 0..2^x - 1 with steps from a set S, use a basis of size x and a Gray code.
12. **Offline ranges.** Sort queries by the right end and keep one basis with latest positions; no memory per prefix.
13. **Deletions.** Offline, use the segment tree over time, or idea 7 with "deletion time" as the index.

## Skeleton: basis with latest positions
```cpp
struct TimedBasis {                                  // answers range queries while r moves to the right
    static const int B = 60; long long v[B]; int pos[B];
    TimedBasis() { memset(v, 0, sizeof v); fill(pos, pos + B, -1); }
    void add(long long x, int p) {
        for (int b = B - 1; b >= 0 && x; b--) if (x >> b & 1) {
            if (!v[b]) { v[b] = x; pos[b] = p; return; }
            if (pos[b] < p) { swap(v[b], x); swap(pos[b], p); }
            x ^= v[b];
        }
    }
    long long maxFrom(int l, long long x = 0) const {  // best x ^ (subset of elements with index >= l)
        for (int b = B - 1; b >= 0; b--) if (v[b] && pos[b] >= l) x = max(x, x ^ v[b]);
        return x;
    }
    bool can(long long x, int l) const {
        for (int b = B - 1; b >= 0; b--) if (x >> b & 1) { if (!v[b] || pos[b] < l) return false; x ^= v[b]; }
        return true;
    }
};
```
Library version without positions: [XorBasis.cpp](../08-Linear-Algebra/XorBasis.cpp).

## Pitfalls
- Use `1LL << b` for b >= 31.
- The empty subset gives 0. If it is not allowed, 0 is reachable only when n > r.
- The k-th smallest needs the reduced form; the plain form gives wrong results.
- In idea 7, swap the vector together with its position.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [845G Shortest Path Problem?](https://codeforces.com/contest/845/problem/G) (2300)
   <details><summary>Hint</summary>Idea 6.</details>
2. [1163E Magical Permutation](https://codeforces.com/contest/1163/problem/E) (2400)
   <details><summary>Hint</summary>Idea 11.</details>
3. [2143F Increasing Xor](https://codeforces.com/contest/2143/problem/F) (2700)
   <details><summary>Hint</summary>Position j can take every value in the span of a[l..j]. How often does that span change?</details>
4. [1336E1 Chiori and Doll Picking (easy version)](https://codeforces.com/contest/1336/problem/E1) (2700)
   <details><summary>Hint</summary>Idea 3. Two methods: one for small rank, one for large rank.</details>

## Check yourself
- Count subsets with XOR equal to x.
- Explain why keeping the latest positions is correct.
- Shortest XOR walk on a triangle with weights 1, 2, 4.

**Add to your library:** your own tested version as `PrefixXorBasis.cpp`.

---
[Previous: Slope trick](22-Slope-Trick.md) | [All guides](README.md) | [Next: NTT and generating functions](24-NTT-and-Generating-Functions.md)
