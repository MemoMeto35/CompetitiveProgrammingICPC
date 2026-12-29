# 09. Hashing, randomness and interactive problems

**Goal:** You write a local interactor in 10 minutes and justify the failure probability of a randomised solution.

**Sheet:** [xor_hashing](https://youkn0wwho.academy/topic-list/xor_hashing), [randomized_algorithms](https://youkn0wwho.academy/topic-list/randomized_algorithms), [interactive_problems](https://youkn0wwho.academy/topic-list/interactive_problems)  
**Read more:** [XOR hashing](https://codeforces.com/blog/entry/85900); [Interactive problems guide](https://codeforces.com/blog/entry/45307)  
**In the plan:** week 4 of [TRAINING-PLAN.md](../TRAINING-PLAN.md)

## Use it when
- You compare sets or multisets of ranges, or ask "does each value appear an even / divisible-by-k number of times?"
- The answer is taken by at least a constant fraction of the elements.
- The statement says "interactive" or gives a query limit.

## Ideas
1. **XOR hashing.** Give each value a random 64-bit number. A range's XOR is 0 exactly when each value appears an even number of times, except with probability about 2^-64 for each comparison.
2. **Sum hashing.** The sum of random values identifies a multiset, so counts matter and not only parity.
3. **Counts mod k.** Keep a counter mod k for each value and hash the vector of counters: H = sum of `cnt[v] mod k` * `r[v]`. Equal prefix hashes mean each count in between is divisible by k.
4. **Add a two-pointer limit.** For "appears exactly 3 times", combine count mod 3 = 0 with a window in which no value appears more than 3 times.
5. **Closed blocks.** A range with even counts everywhere is closed under pairing. A sequence splits into as many closed blocks as it has non-empty prefixes with XOR 0.
6. **Random barriers in 2D.** Give each rectangle a random id, add it in a 2D difference BIT, and compare the prefix values at two points. Equal means the same set of rectangles contains both.
7. **Column signatures.** To find a common pattern, hash every candidate and take the most frequent one in a map. For "flip rows so that a column has exactly one 1", try each cell as that 1.
8. **Sampling.** If at least half the elements are good, 20-30 random picks fail with probability at most 1e-6 to 1e-9. Verify each pick in O(n) or O(log n).
9. **Query budget.** With q yes/no answers you separate at most 2^q cases. If the limit is about log2(n), it is binary search; about 2n usually means a scan with a stack or a tournament.
10. **Order from degrees.** In a tournament, the vertex with the largest out-degree can always win. Sort by degree, then extend the set of possible winners downwards while somebody below beats somebody inside.
11. **Two probes to remove noise.** Ask the same thing in two different contexts and subtract. This cancels an unknown constant.
12. **Arithmetic progressions.** Find the maximum by binary search, sample random elements, and take the gcd of the differences.

## Skeleton
```cpp
// Number of subarrays in which every value appears a multiple of k times.
long long divisibleSubarrays(const vector<int> &a, int k, mt19937_64 &rng) {
    unordered_map<int, unsigned long long> id; unordered_map<int, int> cnt;
    map<unsigned long long, long long> seen; seen[0] = 1;
    unsigned long long h = 0; long long res = 0;
    for (int x : a) {
        if (!id.count(x)) id[x] = rng();
        int &c = cnt[x]; h -= c * id[x]; c = (c + 1) % k; h += c * id[x];
        res += seen[h]++;
    }
    return res;
}
```
Seed with `mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());`.

Local interactor: put every query behind one function `int ask(...)`. In local mode it computes the answer from a hidden array and counts the queries; on the judge it prints and reads.

## Pitfalls
- Plain values instead of random ones make XOR hashing fail: 1 ^ 2 ^ 3 = 0.
- `rand()` returns only 15 bits on Windows. Use `mt19937_64`.
- Flush after every query (`cout << endl`), and stop at once when the judge returns the error value.
- Many comparisons: with 1e10 pairs compared, 32-bit hashes collide; use 64 bits.

## Problems
Solve them in this order. Open a hint only after 30 minutes without progress; idea numbers refer to the list above.

1. [1977D XORificator](https://codeforces.com/contest/1977/problem/D) (2300)
   <details><summary>Hint</summary>Idea 7.</details>
2. [1114E Arithmetic Progression](https://codeforces.com/contest/1114/problem/E) (2200)
   <details><summary>Hint</summary>Idea 12.</details>
3. [869E The Untended Antiquity](https://codeforces.com/contest/869/problem/E) (2400)
   <details><summary>Hint</summary>Idea 6.</details>
4. [1779E Anya's Simultaneous Exhibition](https://codeforces.com/contest/1779/problem/E) (2400)
   <details><summary>Hint</summary>Idea 10.</details>
5. [1418G Three Occurrences](https://codeforces.com/contest/1418/problem/G) (2500)
   <details><summary>Hint</summary>Idea 4.</details>

## Check yourself
- Failure probability of 30 samples when half of the elements are good.
- Write a local interactor for "guess the hidden permutation" in 10 minutes.
- Why does sum hashing detect multiplicities that XOR misses?

**Add to your library:** your own tested version as `XorHashing.cpp`.

---
[Previous: Inclusion-exclusion on multiples and Mobius](08-Mobius-and-Inclusion-Exclusion.md) | [All guides](README.md) | [Next: Flow modelling, min cut and Konig](10-Flow-Modelling.md)
