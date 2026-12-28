/*
 * ============================================================================
 *  ALGORITHM: Binary Trie (0/1 trie) for maximum XOR, global-array version
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Stores non-negative integers bit by bit from the highest bit (lg = 30 bits, values
 *  below 2^30) and keeps cnt[node] = how many stored numbers pass through the node.
 *  query(x) greedily walks to the opposite bit whenever that subtree is non-empty and
 *  returns the MAXIMUM value of x xor y over stored y. O(lg) per operation.
 *  API: init() (root becomes node 1), add(x, +1) inserts, add(x, -1) erases one copy,
 *  query(x). Requires a constant `maxN` (max number of insertions) defined before it.
 *  Differs from XorTrie.cpp, which is a vector-based template offering minimum xor and
 *  "count of xor greater than x" instead of maximum xor.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Maximum xor of a pair in an array (LeetCode "Maximum XOR of Two Numbers in an Array").
 *  - Maximum xor subarray via prefix xors (CSES "Maximum Xor Subarray").
 *  - Multiset with insert / erase / max-xor query (Codeforces 706D "Vasiliy's Multiset").
 *  - Maximum xor path in a weighted tree (xor from root to every node, then pair query).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Minimum xor: prefer the SAME bit d when cnt[trie[t][d]] > 0, otherwise take the other
 *    branch and set bit i in the answer.
 *  - For 60-bit values set lg = 60, make x long long and use 1LL << i in query().
 *  - query() on an empty trie returns 0 (it walks into node 0). For max-xor-with-zero
 *    semantics insert 0 first, as is usual with prefix xors.
 *  - The arrays hold maxN * lg + 2 cells: node 0 is the null node, node 1 the root, and
 *    maxN insertions create at most maxN * lg more. With `#define int long long` the
 *    memory doubles.
 *  - Erasing a value that is not present makes counts negative and corrupts answers.
 *  - Multi-test: call init() per test; nodes are zeroed lazily in newNode(), so no memset.
 *  - Offline trick: sort queries by a limit and insert elements gradually to answer
 *    "max xor with elements <= m" style queries.
 *
 * ============================================================================
 */

const int lg = 30;
int trie[maxN*lg+2][2], cnt[maxN*lg+2], tot=0; // +2: node 0 is the null node, node 1 the root
int newNode(){
    int x = ++tot;
    trie[x][0] = trie[x][1] = 0;
    cnt[x] = 0;
    return x;
}
void init(){
    tot = 0;
    newNode();
}
inline void add(int x, int c){
    int t = 1;
    for(int i = lg-1; i>=0; --i){
        int&p = trie[t][x>>i&1];
        if(!p) p = newNode();
        t = p;
        cnt[t]+=c;
    }
}
inline int query(int x){
    int t = 1;
    int ans = 0;
    for(int i = lg-1;i>=0; --i){
        int d = x>>i&1;
        if(cnt[trie[t][!d]]){
            d^=1;
            ans|=1<<i;
        }
        t = trie[t][d];
    }
    return ans;
}
