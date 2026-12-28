/*
 * ============================================================================
 *  ALGORITHM: Basic Contest Template (macros + debug printer, multi-test)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Starting skeleton for a solution file: bits/stdc++.h, fast I/O, short macros
 *  (ll, pb, vi, all/rall, ar = std::array), loop macros (FOR, f0r, f1r, ROF, R0F,
 *  rep, each), a variadic debug macro bug(x, y, ...) that prints "x : 1 | y : 2",
 *  and print(a) for containers. Globals n, m, k, x, q, array a[maxN] (maxN = 1e6+5)
 *  and mod = 1e9+7 are predeclared. Put the per-test logic in doWork(); main()
 *  reads the number of tests tt and calls it tt times.
 *  Unlike FullTemplate.cpp, int stays 32-bit here (use ll explicitly).
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Any Codeforces / AtCoder / ICPC style problem with "t test cases" input.
 *  - Problems where 32-bit int is enough and memory is tight (no global
 *    long long blow-up as with "#define int long long").
 *  - Quick debugging of several variables at once through bug(a, b, c).
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Single-test problem: comment out "cin >> tt;" in main (it is ON by default).
 *  - Switch modulus by swapping the commented "mod = 998244353" line.
 *  - FOR(i,a,b) is half-open [a,b); f1r(i,a) runs 1..a; ROF(i,a,b) runs b-1..a.
 *  - bug(...) writes to cout, not cerr: remove every call before submitting or
 *    you get Wrong Answer. Change cout to cerr inside __f to make it safe.
 *  - print(a) expands to two statements; do not use it as the body of an
 *    if/for without braces.
 *  - endl is redefined to "\n" (no flush): for interactive problems flush
 *    manually with cout.flush() or undefine the macro.
 *  - Globals are not reset between tests: clear what you use inside doWork()
 *    proportional to n, never memset the whole maxN array per test.
 *
 * ============================================================================
 */

#include<bits/stdc++.h>
using namespace std;

#define ll             long long int
#define ar             array
#define endl           "\n"
#define pb             push_back
#define vi             vector <int>
#define all(p)         p.begin(), p.end()
#define rall(p)        p.rbegin(), p.rend()
#define bug(...)       __f (#__VA_ARGS__, __VA_ARGS__)
#define print(a)       for(auto x : a) cout << x << " "; cout << endl

// loops
#define FOR(i,a,b) for (int i = (a); i < (b); ++i)
#define f0r(i,a) FOR(i,0,a)
#define f1r(i,a) FOR(i,1,a+1)
#define ROF(i,a,b) for (int i = (b)-1; i >= (a); --i)
#define R0F(i,a) ROF(i,0,a)
#define rep(a) f0r(_,a)
#define each(a,x) for (auto& a: x)

template <typename Arg1>
void __f (const char* name, Arg1&& arg1) { cout << name << " : " << arg1 << endl; }
template <typename Arg1, typename... Args>
void __f (const char* names, Arg1&& arg1, Args&&... args)
{
    const char* comma = strchr (names + 1, ',');
    cout.write (names, comma - names) << " : " << arg1 << " | "; __f (comma + 1, args...);
}

int n, m, k, x, q;
const int maxN = 1e6+5;
const int mod = 1e9 + 7;
// const int mod = 998244353;

int a[maxN];

void doWork() {
    cin >> n;

}

int32_t main()
{
    ios_base::sync_with_stdio(0); cin.tie(0);

    int tt = 1;
    cin >> tt;
    rep(tt){
        doWork();
    }
    return 0;
}
