/*
 * ============================================================================
 *  ALGORITHM: XOR Trie (binary trie template: min xor, count of xor greater than x)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Vector-based binary trie, templated on the value type T and the number of bits, with a
 *  per-node counter so it behaves as a multiset. Root is node 0, nodes are created on
 *  demand. O(bits) per operation.
 *  API: xortrie<int, 30> t;  t.insert(v);  t.erase(v);
 *       t.min(v)          -> minimum of v xor a over stored a
 *       t.get_count(v, x) -> how many stored a satisfy (a xor v) > x
 *  Differs from BinaryTrie.cpp, which uses fixed global arrays and answers MAXIMUM xor.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Count pairs / subarrays with xor greater (or less) than k using prefix xors
 *    (SPOJ "SUBXOR" is the "less than k" twin).
 *  - Minimum xor pair, minimum xor with a query value under insertions and deletions.
 *  - K-th smallest pairwise xor via binary search on the answer + get_count.
 *  - Xor minimum spanning tree (Boruvka / divide by highest bit with min-xor queries).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Count of xor < x: mirror get_count, adding the sibling subtree when bit k of x is 1.
 *    Count of xor >= x is get_count(v, x - 1) for x > 0.
 *  - Maximum xor: copy min() but prefer the child j ^ 1 and set the bit when you take it.
 *  - val and the limit x are both of type T, so xortrie<long long, 60> works for 60-bit
 *    values; x must be non-negative and bits must cover the highest set bit of x.
 *  - min() on an empty trie returns garbage (it keeps falling back to node 0); make sure
 *    at least one element is stored.
 *  - erase() of a value that was never inserted creates nodes and drives counts negative.
 *  - The member is named min, so inside the struct an unqualified min(a, b) will not find
 *    std::min; write std::min explicitly if you extend the struct.
 *  - Call trie.reserve / cnt.reserve with n * bits for speed on large inputs.
 *
 * ============================================================================
 */

template <class T, int bits> struct xortrie {
    vector<array<int, 2>> trie = {{0, 0}};
    vector<int> cnt = {0};
 
    xortrie() {}
 
    void update(T val, int delta) {
        int node = 0;
        for (int i = bits - 1; i >= 0; i--) {
            int j = (val & (1ll << i) ? 1 : 0);
            if (trie[node][j] == 0) {
                trie[node][j] = trie.size();
                trie.push_back({0, 0});
                cnt.push_back(0);
            }
            node = trie[node][j];
            cnt[node] += delta;
        }
    }
 
    void insert(T val) {
        update(val, 1);
    }
 
    void erase(T val) {
        update(val, -1);
    }
 
    T get_count(T val, T x) { // how many a[i]^v>x;
        T ans = 0;
        int node = 0;
        for (int i = bits - 1; i >= 0; i--) {
            int k = x >> i & 1;
            int j = (val >> i & 1) ^ k;
            if (!k && trie[node][j ^ 1]) ans += cnt[trie[node][j ^ 1]];
            if (trie[node][j] && cnt[trie[node][j]]) node = trie[node][j];
            else return ans;
        }
        return ans;
    }
 
    T min(T val) { // minmum xor with val;
        T ans = 0;
        int node = 0;
        for (int i = bits - 1; i >= 0; i--) {
            int j = (val & (1ll << i) ? 1 : 0);
            if (trie[node][j] && cnt[trie[node][j]]) {
                node = trie[node][j];
            } else {
                ans |= (1ll << i);
                node = trie[node][j ^ 1];
            }
        }
        return ans;
    }
};
