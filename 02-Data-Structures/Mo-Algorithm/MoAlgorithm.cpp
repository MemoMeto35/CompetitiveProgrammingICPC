/*
 * ============================================================================
 *  ALGORITHM: Mo's Algorithm (offline sqrt decomposition of range queries)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Answers offline range queries [l, r] on a static array by sorting them by
 *  (block of l, then r) and moving two pointers, adding / removing one element
 *  at a time. Total pointer movement is O((n + q) * sqrt(n)) times the cost of
 *  one add / remove. This file is a complete program for "number of DISTINCT
 *  values in [l, r]": cnt[x] is the frequency of x in the window and "sum" the
 *  current answer. Input: n, the array, q, then 1-indexed l r pairs (converted
 *  to 0-indexed). Block size B = 600 is fixed; odd blocks sort r descending
 *  (odd-even trick, about 2x fewer moves). Values must lie in [0, N), N = 1e6+9.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Distinct values in a range (SPOJ "DQUERY", CSES "Distinct Values Queries").
 *  - Sum of cnt[x]^2 * x over a range (Codeforces 86D "Powerful Array").
 *  - Most frequent value / number of values occurring exactly k times.
 *  - Count pairs (i, j) in [l, r] with a[i] xor a[j] = k using prefix xors
 *    (Codeforces 617E "XOR and Favorite Number").
 *  - Subtree / path queries after flattening the tree with an Euler tour.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - To solve another problem only rewrite the four add / rem functions and
 *    the global answer; split left / right versions exist for cases where the
 *    side matters (e.g. prefix-xor pair counting, deque-like structures).
 *  - Tune B: about n / sqrt(q) is optimal (sqrt(n) when q ~ n). 600 suits
 *    n around 3e5; for n = 1e5 try 300, or compute it at run time.
 *  - Values up to 1e9 or negative: coordinate-compress first, otherwise
 *    cnt[x] is out of bounds.
 *  - Keep the given order of the while loops: it guarantees the window never
 *    becomes "negative" (l > r + 1), which would remove elements not present.
 *  - If remove is hard (e.g. max), use rollback Mo (add-only with undo).
 *  - With point updates use Mo with time: block size n^(2/3), sort by
 *    (l block, r block, time).
 *  - add / rem should be O(1); a map or set inside them usually gives TLE.
 *
 * ============================================================================
 */

#include<bits/stdc++.h>
using namespace std;

const int N = 1e6 + 9, B = 600;
struct query {
    int l, r, id;
    bool operator < (const query &x) const {
        if(l / B == x.l / B) return ((l / B) & 1) ? r > x.r : r < x.r;
        return l / B < x.l / B;
    }
};
int cnt[N];
int a[N];
long long sum = 0;
inline void add_left(int i) {
    int x = a[i];
    if(!cnt[x])
        sum++;
    ++cnt[x];
}
inline void add_right(int i) {
    int x = a[i];
    if(!cnt[x])
        sum++;
    ++cnt[x];
}
inline void rem_left(int i) {
    int x = a[i];
    if(cnt[x]==1)--sum;
    --cnt[x];
}
inline void rem_right(int i) {
    int x = a[i];
    if(cnt[x]==1)--sum;
    --cnt[x];
}
long long ans[N];
int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);

  int n, q;
    cin >> n;
    for(int i = 0; i < n; i++) cin >> a[i];
    cin >> q;
    vector<query> Q(q);
    for(int i = 0; i < q; i++) {
        cin >> Q[i].l >> Q[i].r;
        Q[i].l--, Q[i].r--;
        Q[i].id = i;
    }
    sort(Q.begin(), Q.end());
    int l = 0, r = -1;
    for(int i = 0; i < q; i++) {
        int L = Q[i].l, R = Q[i].r;
        if(R < l) {
            while (l > L) add_left(--l);
            while (l < L) rem_left(l++);
            while (r < R) add_right(++r);
            while (r > R) rem_right(r--);
        } else {
            while (r < R) add_right(++r);
            while (r > R) rem_right(r--);
            while (l > L) add_left(--l);
            while (l < L) rem_left(l++);
        }
        ans[Q[i].id] = sum;
    }
    for(int i = 0; i < q; i++) cout << ans[i] << '\n';
    return 0;
}
