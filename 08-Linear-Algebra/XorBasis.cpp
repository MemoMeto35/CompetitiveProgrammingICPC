/*
 * ============================================================================
 *  ALGORITHM: XOR Linear Basis (Gaussian elimination over GF(2))
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Maintains a basis of the vector space spanned (under XOR) by the inserted
 *  numbers. basis[i] holds a vector whose highest set bit is i (or 0 if none).
 *  add(x): reduces x by the basis; returns 1 and stores it if x is independent
 *          of what was inserted before, returns 0 if x is already representable.
 *  queryMaxSubSet(): maximum XOR obtainable from any subset, built greedily
 *          from the top bit down.
 *  sz = current rank. O(lg) per operation, O(lg) memory.
 *  lg = 30, so values must be below 2^30 (non-negative). Global state.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Maximum XOR of a subset (SPOJ "XMAX").
 *  - Can value x be formed as a XOR of a subset? How many subsets give x?
 *    (answer 2^(n - sz) if representable; Codeforces 959F).
 *  - Number of distinct subset XORs = 2^sz.
 *  - Maximum number of segments with no zero-XOR sub-collection
 *    (Codeforces 1101G) - answer is the rank.
 *  - Max XOR path in a graph: basis of cycle XORs plus dist XOR.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - For 64-bit values set lg = 60/62, make everything long long and write
 *    (x >> i) & 1 with a long long shift.
 *  - Max XOR with a starting value v: start with ans = v instead of 0.
 *    Min XOR: take basis[i] only when it clears bit i of ans.
 *  - k-th smallest subset XOR: first fully reduce the basis (make each pivot
 *    bit appear in one vector only), then read the bits of k.
 *  - "Is x representable?" - copy the loop of add() without inserting.
 *  - Queries on a range [l, r]: keep a prefix basis storing for each vector the
 *    latest index, always keeping the most recent vector at each bit.
 *  - Merging two bases: insert the <= lg vectors of one into the other.
 *  - To reuse between test cases, clear basis[] and sz; wrap in a struct if you
 *    need several bases. The name add() clashes with the FWHT helpers.
 *
 * ============================================================================
 */

const int lg = 30;
int basis[lg];
int sz = 0;
int add(int x){
    for(int i = lg-1;i>=0;--i){
        if(x>>i&1){
            if(!basis[i]){
                sz++;
                basis[i] = x;
                return 1;
            }
            x^=basis[i];
        }
    }
    return 0;
}
int queryMaxSubSet(){
    int ans = 0;
    for(int i = lg-1; i>=0;--i){
        if(!(ans>>i&1)){
            ans^=basis[i];
        }
    }
    return ans;
}
