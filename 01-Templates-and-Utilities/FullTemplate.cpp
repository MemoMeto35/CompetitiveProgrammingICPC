/*
 * ============================================================================
 *  ALGORITHM: Full Contest Template (int = long long, debug, timer, PBDS stub)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Heavier starting skeleton than BasicTemplate.cpp / SimpleTemplate.cpp:
 *  "#define int long long int" and "#define double long double" make every int
 *  64-bit and every double extended precision. Provides F/S, pb, vi, pii, vpi,
 *  all/rall, que_min (min-heap type), loop macros (FOR, f0r, ROF, R0F, rep, each),
 *  the variadic bug(...) debug printer and print(a). Globals: n, m, x, k, t, q,
 *  adjacency list adj[maxN], array a[maxN] (maxN = 2e5 + 5), mod = 1e9+7.
 *  Logic goes in solve(); main() runs it tt times (default 1, single test) and
 *  prints the run time to cerr. PBDS ordered_set lines are present but commented.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Graph problems (adj[] is ready) and anything where sums overflow 32 bits.
 *  - Problems needing an order-statistics set: uncomment the three PBDS lines
 *    and the ordered_set alias (see OrderedSet_PBDS.cpp).
 *  - Local timing of heavy solutions through the "Run Time" line on cerr.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Multi-test problem: uncomment "cin >> tt;". Then clear adj[1..n] per test.
 *  - maxN is 2e5 + 5 (slack for 1-indexed nodes); raise it when n is larger.
 *  - Because int is long long, main must be "int32_t main", printf("%d") is
 *    wrong, and big arrays use twice the memory (watch MLE; a 1e7 array of
 *    "int" is 80 MB).
 *  - "#define double long double" makes floating code slower; drop it if TLE.
 *  - que_min is a type: write "que_min pq;".
 *  - bug(...) prints to cout: delete calls before submitting.
 *  - PBDS reminder: find_by_order(k) returns an iterator (dereference it),
 *    order_of_key(v) returns a count (number of keys strictly less than v).
 *
 * ============================================================================
 */

/*
    Always Pray And Trust Allah:) ||
    Always Think Rigorously || 
    Avoid Illusion Of Understanding ||
    Do Something Instead Of NOTHING ||
    Always Stay Organized ||
    Never Stop Thinking Till The Last Second ||
    Memoize Solutions To Solve Harder Ones;
*/

#include<bits/stdc++.h>
// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
// using namespace __gnu_pbds;

using namespace std;

#define int            long long int
#define F              first
#define S              second
#define pb             push_back
#define vi             vector <int>
#define pii            pair <int, int>
#define vpi            vector <pii>
#define ar             array
#define endl           "\n"
#define all(p)         p.begin(), p.end()
#define rall(p)        p.rbegin(), p.rend()
#define double         long double
#define que_min        priority_queue <int, vi, greater<int>>
#define bug(...)       __f (#__VA_ARGS__, __VA_ARGS__)
#define print(a)       for(auto x : a) cout << x << " "; cout << endl

// loops
#define FOR(i,a,b) for (int i = (a); i < (b); ++i)
#define f0r(i,a) FOR(i,0,a)
#define ROF(i,a,b) for (int i = (b)-1; i >= (a); --i)
#define R0F(i,a) ROF(i,0,a)
#define rep(a) f0r(_,a)
#define each(a,x) for (auto& a: x)


// template<class T> using ordered_set =tree<T, null_type, less<T>, rb_tree_tag,tree_order_statistics_node_update> ;
// s.find_by_order(k) returns an iterator to the k-th smallest (0-indexed);
// s.order_of_key(val) returns the number of elements strictly less than val;

template <typename Arg1>
void __f (const char* name, Arg1&& arg1) { cout << name << " : " << arg1 << endl; }
template <typename Arg1, typename... Args>
void __f (const char* names, Arg1&& arg1, Args&&... args)
{
    const char* comma = strchr (names + 1, ',');
    cout.write (names, comma - names) << " : " << arg1 << " | "; __f (comma + 1, args...);
}

int n, m, x, k, t, q;
const int maxN = 2e5 + 5;
const int mod = 1e9 + 7;
vi adj[maxN];
int a[maxN];

void solve() {
    cin >> n;

}

int32_t main()
{
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    clock_t z = clock();

    int tt = 1;
    // cin >> tt;
    while (tt--) solve();
    cerr << "Run Time : " << ((double)(clock() - z) / CLOCKS_PER_SEC) << endl;
    return 0;
}
