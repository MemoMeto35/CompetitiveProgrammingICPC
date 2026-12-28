/*
 * ============================================================================
 *  ALGORITHM: Weighted (Augmented / Potential) DSU
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Union-Find that also maintains difference constraints between elements.
 *  Each node keeps diff[x] = value[x] - value[parent[x]]; after find(x) it is
 *  value[x] - value[root]. merge(a, b, d) asserts "value[a] - value[b] = d":
 *  if a and b are already connected and the stored difference disagrees it
 *  increments "flaw" and returns false, otherwise it links the roots with the
 *  right offset and returns true. query(a, b) returns value[a] - value[b], or
 *  the sentinel -1e9 when they are in different components (unknown).
 *  Path compression only: O(log n) amortized. 0-indexed, AugmentedDsu d(n).
 *  Generalizes DSU_Bipartite.cpp (which is the same idea modulo 2).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - "A is heavier than B by w" then "how much heavier is A than B?"
 *    (AtCoder ABC 087 D "People on a Line", ACL-style potential DSU tasks).
 *  - Checking consistency of statements about sums of ranges: a range sum
 *    [l, r] = s is the constraint pref[r] - pref[l-1] = s
 *    (HDU "How Many Answers Are Wrong").
 *  - Relations modulo k such as the food chain problem (POJ "Food chain").
 *  - Counting contradictory statements (the flaw counter).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Range-sum statements: use n + 1 nodes for prefix indices 0..n and call
 *    merge(r, l - 1, s) with 1-indexed l, r.
 *  - Modular relations: take every diff update and comparison mod k
 *    (normalize negatives). XOR relations: replace + and - by ^.
 *  - Ratios (a / b = w): store doubles and multiply / divide, or use logs.
 *  - diff is int: sums of many weights overflow; switch the vector and the
 *    d parameter to long long (and pick a different "unknown" sentinel).
 *  - -1e9 can collide with a legitimate answer: prefer returning a bool /
 *    optional, or check find(a) == find(b) before calling query.
 *  - No union by size: recursion in find can be deep on a long chain; adding
 *    union by size requires negating the offset when the roots are swapped.
 *
 * ============================================================================
 */

struct AugmentedDsu {
    int flaw;     //counting numbers of inconsistent assertions
    vector<int>diff,parent;
    AugmentedDsu(int n) {
        flaw = 0;
        diff.resize(n);parent.resize(n);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
            diff[i] = 0;
        }
    }
    int find(int x) {
        if (parent[x] == x) return x;
        int rx = find(parent[x]);  // rx is the root of x
        diff[x] = diff[parent[x]] + diff[x]; //add all potentials along the path,i.e.,potential calculated wrt root
        parent[x] = rx;
        return rx;
    }
    bool merge(int a, int b, int d) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb && diff[a] - diff[b] != d) {
            flaw++;
            return false;
        } else if (ra != rb) {
            diff[ra] = d + diff[b] - diff[a];
            parent[ra] = rb;
        }
        return true;
    }
    int query(int a,int b){
        int ra = find(a);
        int rb = find(b);
        if(ra != rb){
            //can't get answer
            return -1e9;
        }
        return diff[a] - diff[b];
    }
};
