/*
 * ============================================================================
 *  ALGORITHM: 2-SAT (inline lambda version, Tarjan SCC)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Same 2-SAT solver as TwoSAT.cpp (implication graph, SCCs with Tarjan,
 *  variable is true iff its node comes later in topological order than its
 *  negation), but written as a paste-into-solve() skeleton with lambdas
 *  instead of a class. O(N + M).
 *  IMPORTANT DIFFERENCE: here N is the number of NODES (2 * n, n = number of
 *  variables), not the number of variables. Literal for variable i is 2 * i,
 *  negation is 2 * i + 1
 *  (Not(x) = x ^ 1). Lambdas: Or(a,b), Same(a,b) (a == b), Differs(a,b)
 *  (a != b), Enforce(a) (a must be true). Add clauses between the lambda
 *  definitions and the DFS. Prints -1 when unsatisfiable, else fills is_one.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Giant Pizza".
 *  - Library Checker "2 Sat".
 *  - Two-colouring with mixed "same / different" constraints (Same / Differs).
 *  - Switch / lamp problems: each lamp is controlled by exactly two switches
 *    and must end on, giving a Same or Differs clause per lamp.
 *  - Placement problems: each item picks one of two options, conflicts forbid
 *    some pairs.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - `int n = 0;` at the top is the one line you must fill in (number of
 *    variables); N = 2 * n is derived from it. Left at 0 the solver does nothing.
 *  - is_one[i] (size N / 2) holds the value of variable i after the last loop;
 *    print or use it there.
 *  - There is no `implies` lambda; a -> b is simply Or(Not(a), b).
 *  - "At most one of a, b" is Or(Not(a), Not(b)); "a false" is Enforce(Not(a)).
 *  - To get the lexicographically smallest assignment this SCC method is not
 *    enough; use the O(N * M) try-and-propagate approach instead.
 *  - Being inline, it is easy to rebuild G inside a binary search loop: wrap
 *    the whole block in a `check(mid)` lambda returning satisfiable or not.
 *  - Recursive std::function DFS; deep recursion on very large instances.
 *
 * ============================================================================
 */

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void hassan(){
    int n = 0; // <-- SET THIS: number of boolean variables (or read it from input)
    int N = 2 * n; // number of nodes: literal 2 * i = variable i, 2 * i + 1 = its negation
    vector<vector<int>> G(N);

    auto Not = [&](int a){
        return (a ^ 1);
    };

    auto Or = [&] (int a , int b){
        G[Not(a)].push_back(b);
        G[Not(b)].push_back(a);
    };

    auto Same = [&](int a , int b){
        G[a].push_back(b);
        G[b].push_back(a);
        G[Not(a)].push_back(Not(b));
        G[Not(b)].push_back(Not(a));
    };

    auto Differs = [&](int a , int b){
        G[a].push_back(Not(b)); // on -> off
        G[b].push_back(Not(a)); // on -> off
        G[Not(a)].push_back(b); // off -> on
        G[Not(b)].push_back(a); // off -> on
    };

    auto Enforce = [&](int a){
        G[Not(a)].push_back(a);
    };


    vector<int> vis(N) , id(N) , low(N);
    vector<vector<int>> C;
    stack<int> st;
    int timer = -1;

    function<void(int)> dfs = [&](int a){
        low[a] = id[a] = ++timer;
        vis[a] = 1;
        st.push(a);

        for(auto &b : G[a]){
            if(! vis[b])
                dfs(b);
            if(vis[b] == 1)
                low[a] = min(low[a] , low[b]);
        }

        if(id[a] == low[a]){
            C.emplace_back();
            while(1){
                auto b = st.top();
                st.pop();
                C.back().push_back(b);
                vis[b] = 2;
                if(a == b)
                    break;
            }
        }
    };

    for(int i = 0; i < N; i ++){
        if(! vis[i]){
            dfs(i);
        }
    }

    int k = C.size();
    reverse(C.begin() , C.end());
    for(int i = 0; i < k; i ++){
        for(auto &a : C[i])
            id[a] = i;
    }

    vector<int> is_one(N / 2);
    for(int i = 0; i < N; i += 2){
        if(id[i] == id[i + 1]){
            cout << "-1\n";
            return;
        }
        is_one[i / 2] = id[i] > id[i + 1];
    }
}

int main(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    // int t; cin >> t; while(t --)
    hassan();
}
