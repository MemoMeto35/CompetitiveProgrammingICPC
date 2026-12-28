/*
 * ============================================================================
 *  ALGORITHM: 2-SAT (implication graph + Tarjan SCC), class template
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  Decides satisfiability of a conjunction of clauses over boolean variables
 *  where each clause has two literals, and outputs an assignment. Each clause
 *  (a OR b) becomes implications !a -> b and !b -> a; the formula is
 *  satisfiable iff no variable shares an SCC with its negation. O(N + M).
 *  Usage: `TwoSat<int> ts(n);` for n variables. LITERAL ENCODING: variable i
 *  true is node 2 * i, its negation is 2 * i + 1 (Not(x) = x ^ 1). Every
 *  method takes literals, not variable indices. Methods: Or(a,b), AND(a,b)
 *  (really "a == b"), XOR(a,b) (a != b), implies(a,b), MUST(a) (force a true).
 *  solve() returns a vector of n values 0/1, or {-1} if unsatisfiable.
 *  TwoSAT_V2.cpp is the same logic as inline lambdas inside a function.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - CSES "Giant Pizza": each person wants at least one of two wishes.
 *  - Library Checker "2 Sat".
 *  - Codeforces 228E "The Road to Berland is Paved With Good Intentions"
 *    (XOR / equality constraints between cities).
 *  - Choose one of two positions/labels per object with pairwise conflicts.
 *  - Binary search on the answer + 2-SAT feasibility check.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - "At most one of a, b" is Or(Not(a), Not(b)); "exactly one" is XOR(a, b);
 *    "a is false" is MUST(Not(a)).
 *  - "At most one among k literals" needs prefix-helper variables (O(k) extra
 *    variables and clauses) instead of O(k^2) pairwise clauses.
 *  - Classic mistake: passing variable indices 0, 1, 2 instead of literals.
 *    Node 1 is !x0, not x1; always write 2 * i (see the usage block at the end).
 *  - AND is misnamed: it adds a <-> b (equivalence), not "a and b are true".
 *    For a real AND call MUST(a); MUST(b).
 *  - The template parameter T is only used by the unused member is_one.
 *  - With n == 1 a valid answer {0} or {1} is still distinguishable from {-1},
 *    but always test `res[0] == -1` right after solve(), before reading values.
 *  - Recursive std::function DFS over 2n nodes: watch stack depth for n ~ 1e6.
 *
 * ============================================================================
 */

template <typename T>
class TwoSat {
public:
    int N;
    std::vector<std::vector<int>> G;
    std::vector<T> is_one;

    TwoSat(int n) : N(n), G(2 * n) {}

    int Not(int a) {
        return (a ^ 1);
    }

    // Add an OR clause: a OR b
    void Or(int a, int b) {
        G[Not(a)].push_back(b);
        G[Not(b)].push_back(a);
    }

    // Add an equivalence clause: a == b (both true or both false).
    // NOT "a and b are both true" -- for that call MUST(a); MUST(b);
    void AND(int a, int b) {
        G[a].push_back(b);
        G[b].push_back(a);
        G[Not(a)].push_back(Not(b));
        G[Not(b)].push_back(Not(a));
    }

    // Add a XOR clause: a != b
    void XOR(int a, int b) { // this or that
        G[a].push_back(Not(b)); // a -> !b
        G[b].push_back(Not(a)); // b -> !a
        G[Not(a)].push_back(b); // !a -> b
        G[Not(b)].push_back(a); // !b -> a
    }

    void implies(int a, int b){
        G[(a)].push_back(b); // a -> b
        G[Not(b)].push_back(Not(a)); // !b -> !a
    }

    // MUST that a is true (a must be true)
    void MUST(int a) {
        G[Not(a)].push_back(a);
    }

    // Strongly Connected Components (SCC) algorithm using Tarjan's method
    std::vector<int> solve() {
        std::vector<int> vis(2 * N), id(2 * N), low(2 * N);
        std::vector<std::vector<int>> C;
        std::stack<int> st;
        int timer = -1;

        // DFS function to discover SCCs
        std::function<void(int)> dfs = [&](int a) {
            low[a] = id[a] = ++timer;
            vis[a] = 1;
            st.push(a);

            for (auto &b : G[a]) {
                if (!vis[b]) {
                    dfs(b);
                }
                if (vis[b] == 1) {
                    low[a] = std::min(low[a], low[b]);
                }
            }

            if (id[a] == low[a]) {
                C.emplace_back();
                while (true) {
                    auto b = st.top();
                    st.pop();
                    C.back().push_back(b);
                    vis[b] = 2;
                    if (a == b) break;
                }
            }
        };

        // Run DFS for all nodes
        for (int i = 0; i < 2 * N; i++) {
            if (!vis[i]) {
                dfs(i);
            }
        }

        int k = C.size();
        std::reverse(C.begin(), C.end());

        // Assign component ids
        for (int i = 0; i < k; i++) {
            for (auto &a : C[i]) {
                id[a] = i;
            }
        }
        // Check for satisfiability and assign truth values
        std::vector<int> result(N);
        for (int i = 0; i < N; i++) {
            if (id[2 * i] == id[2 * i + 1]) {
                // If a variable and its negation belong to the same SCC, it's unsatisfiable
                return {-1};
            }
            result[i] = id[2 * i] > id[2 * i + 1];
        }

        return result;
    }
};
/*
    how to use this temp
    int N = 4; // Number of variables
    TwoSat<int> solver(N);
    if you want to say if(a) pass 2*a;
    if you want to say if(!a) pass (2*a)^1;

    // Adding 2-SAT clauses (arguments are LITERALS: 2*i = xi, (2*i)^1 = !xi)
    solver.AND(2*0, 2*1);  // x0 == x1
    solver.XOR(2*1, 2*2); // x1 != x2
    solver.Or(2*2, 2*3);    // x2 OR x3
    solver.implies(2*2, 2*3); // x2 implies x3 if(x2) then has to be x3;
    solver.MUST((2*0)^1);     // x0 must be false

    std::vector<int> solution = solver.solve(); // if unsatisfiable, solution[0] = -1;
*/
