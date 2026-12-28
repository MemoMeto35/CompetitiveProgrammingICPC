/*
 * ============================================================================
 *  ALGORITHM: Minimal Contest Template (fast I/O + multi-test loop)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  The smallest possible skeleton: bits/stdc++.h, "ll" for long long,
 *  maxN = 1e6+5, fast I/O and a test-case loop that reads tt and calls
 *  IHateThis() once per test. No macros, no debug helpers, no globals besides
 *  maxN. Use it when you want clean code without macro noise; BasicTemplate.cpp
 *  adds loop/debug macros and FullTemplate.cpp also redefines int as long long.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Easy / implementation problems (Codeforces Div2 A-B style) with t tests.
 *  - Writing a brute force or a generator next to the main solution for
 *    stress testing (pair it with RandomGenerator.cpp).
 *  - Sharing readable code with teammates who do not use your macros.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - Single-test problem: delete or comment "cin >> tt;" (it is ON by default).
 *  - int is 32-bit here: use ll for sums and products (n * n with n = 1e5
 *    already overflows int).
 *  - sync_with_stdio(0) is set: do not mix scanf/printf with cin/cout.
 *  - For interactive problems use endl (real flush) or cout.flush() after
 *    every query; cin.tie(0) disables the automatic flush.
 *  - "Case #x:" style output: turn the while loop into
 *    for (int tc = 1; tc <= tt; tc++) and print tc before calling the solver.
 *
 * ============================================================================
 */

#include<bits/stdc++.h>
using namespace std;

#define ll            long long int
const int maxN = 1e6+5;

void IHateThis() {
    int n; cin >> n;
    
}

int32_t main()
{
    ios_base::sync_with_stdio(0); cin.tie(0);

    int tt = 1;
    cin >> tt;
    while (tt--) IHateThis();
    return 0;
}
