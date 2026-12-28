# Competitive Programming / ICPC Code Library

Every `.cpp` file starts with a header: **Algorithm** - **What it does** - **Classical problems** - **How to play around with it**, followed by the code.

## 01-Templates-and-Utilities

- [BasicTemplate.cpp](01-Templates-and-Utilities/BasicTemplate.cpp) - Basic Contest Template (macros + debug printer, multi-test)
- [BigInt.cpp](01-Templates-and-Utilities/BigInt.cpp) - Big Integer (arbitrary precision, decimal string based)
- [CoordinateCompression.cpp](01-Templates-and-Utilities/CoordinateCompression.cpp) - Coordinate Compression
- [FullTemplate.cpp](01-Templates-and-Utilities/FullTemplate.cpp) - Full Contest Template (int = long long, debug, timer, PBDS stub)
- [MatrixRotateAndMirror.cpp](01-Templates-and-Utilities/MatrixRotateAndMirror.cpp) - Square Matrix Rotation (90 degrees clockwise) and Mirror
- [MaximumZeroSubmatrix.cpp](01-Templates-and-Utilities/MaximumZeroSubmatrix.cpp) - Largest All-Zero Submatrix (monotonic stack, O(n*m))
- [OrderedSet_PBDS.cpp](01-Templates-and-Utilities/OrderedSet_PBDS.cpp) - Ordered Set (GNU PBDS order-statistics tree)
- [Pragmas.cpp](01-Templates-and-Utilities/Pragmas.cpp) - GCC Optimization Pragmas (Ofast, unroll-loops, AVX2, popcnt)
- [RandomGenerator.cpp](01-Templates-and-Utilities/RandomGenerator.cpp) - Random Number Generator (mt19937_64 seeded by clock)
- [SimpleTemplate.cpp](01-Templates-and-Utilities/SimpleTemplate.cpp) - Minimal Contest Template (fast I/O + multi-test loop)
- [StringAndConstantsCheatSheet.cpp](01-Templates-and-Utilities/StringAndConstantsCheatSheet.cpp) - String / Constants Cheat Sheet (case conversion, lookup tables)

## 02-Data-Structures

### 02-Data-Structures/DSU

- [AugmentedDSU.cpp](02-Data-Structures/DSU/AugmentedDSU.cpp) - Weighted (Augmented / Potential) DSU
- [DSU.cpp](02-Data-Structures/DSU/DSU.cpp) - Disjoint Set Union (Union-Find) with path compression + size
- [DSU_Bipartite.cpp](02-Data-Structures/DSU/DSU_Bipartite.cpp) - DSU with Parity (online bipartiteness check)
- [DSU_Rollback.cpp](02-Data-Structures/DSU/DSU_Rollback.cpp) - DSU with Rollback (undo last merge, no path compression)
- [DSU_WithExtras.cpp](02-Data-Structures/DSU/DSU_WithExtras.cpp) - DSU Variants Collection (plain, bipartite parity, rollback)

### 02-Data-Structures/Fenwick-Tree

- [FenwickTree.cpp](02-Data-Structures/Fenwick-Tree/FenwickTree.cpp) - Fenwick Tree (Binary Indexed Tree), point update / prefix sum
- [FenwickTree2D.cpp](02-Data-Structures/Fenwick-Tree/FenwickTree2D.cpp) - 2D Fenwick Tree (point update, prefix rectangle sum)

### 02-Data-Structures/Mo-Algorithm

- [MoAlgorithm.cpp](02-Data-Structures/Mo-Algorithm/MoAlgorithm.cpp) - Mo's Algorithm (offline sqrt decomposition of range queries)

### 02-Data-Structures/Segment-Tree

- [LazyPropagation.cpp](02-Data-Structures/Segment-Tree/LazyPropagation.cpp) - Lazy Propagation Segment Tree (range update, range query)
- [PersistentSegmentTree.cpp](02-Data-Structures/Segment-Tree/PersistentSegmentTree.cpp) - Persistent Segment Tree (point add, range sum, k-th between two versions)
- [SegmentTree.cpp](02-Data-Structures/Segment-Tree/SegmentTree.cpp) - Segment Tree (point / range add, range sum) - compact 2n-1 node layout
- [SegmentTree_WithLazy.cpp](02-Data-Structures/Segment-Tree/SegmentTree_WithLazy.cpp) - Segment Tree with optional Lazy Propagation (range add, range min / sum)

### 02-Data-Structures/Sparse-Table

- [SparseTable.cpp](02-Data-Structures/Sparse-Table/SparseTable.cpp) - Sparse Table (static idempotent range queries in O(1))

### 02-Data-Structures/Treap

- [ImplicitLazyTreap.cpp](02-Data-Structures/Treap/ImplicitLazyTreap.cpp) - Implicit Treap with Lazy Propagation (add, reverse, rotate, sum / min)
- [ImplicitTreap.cpp](02-Data-Structures/Treap/ImplicitTreap.cpp) - Implicit Treap (sequence with insert-at-position and range reverse)
- [ImplicitTreap_V2.cpp](02-Data-Structures/Treap/ImplicitTreap_V2.cpp) - Implicit Treap with parent pointers (reverse + index-of-value lookup)

### 02-Data-Structures/Trie

- [BinaryTrie.cpp](02-Data-Structures/Trie/BinaryTrie.cpp) - Binary Trie (0/1 trie) for maximum XOR, global-array version
- [Trie.cpp](02-Data-Structures/Trie/Trie.cpp) - Trie (prefix tree) over lowercase strings with insert / erase / count
- [XorTrie.cpp](02-Data-Structures/Trie/XorTrie.cpp) - XOR Trie (binary trie template: min xor, count of xor greater than x)

## 03-Graphs

### 03-Graphs/Connectivity

- [ArticulationPoints.cpp](03-Graphs/Connectivity/ArticulationPoints.cpp) - Articulation Points (Cut Vertices) - Tarjan low-link DFS
- [Bridges.cpp](03-Graphs/Connectivity/Bridges.cpp) - Bridges, 2-Edge-Connected Components and Bridge Tree (struct)
- [Bridges_And_BridgeTree.cpp](03-Graphs/Connectivity/Bridges_And_BridgeTree.cpp) - Bridge Tree (2-edge-CC) + Biconnected Components / Block-Cut Tree
- [DominatorTree.cpp](03-Graphs/Connectivity/DominatorTree.cpp) - Dominator Tree (Lengauer-Tarjan, semi-dominators + DSU)
- [SCC.cpp](03-Graphs/Connectivity/SCC.cpp) - Strongly Connected Components - Kosaraju (struct) + Tarjan (snippet)
- [SCC_Condensation.cpp](03-Graphs/Connectivity/SCC_Condensation.cpp) - SCC + Condensation DAG (Kosaraju, struct)
- [TwoSAT.cpp](03-Graphs/Connectivity/TwoSAT.cpp) - 2-SAT (implication graph + Tarjan SCC), class template
- [TwoSAT_V2.cpp](03-Graphs/Connectivity/TwoSAT_V2.cpp) - 2-SAT (inline lambda version, Tarjan SCC)

### 03-Graphs/Euler-Path

- [EulerPathAndCircuit.cpp](03-Graphs/Euler-Path/EulerPathAndCircuit.cpp) - Euler Path / Circuit (Hierholzer) - directed and undirected
- [EulerWalk.cpp](03-Graphs/Euler-Path/EulerWalk.cpp) - Eulerian Walk (iterative Hierholzer, KACTL style)

### 03-Graphs/Minimum-Spanning-Tree

- [Kruskal.cpp](03-Graphs/Minimum-Spanning-Tree/Kruskal.cpp) - Minimum Spanning Tree - Kruskal (sort edges + DSU)
- [Prim.cpp](03-Graphs/Minimum-Spanning-Tree/Prim.cpp) - Minimum Spanning Tree - Prim (set of candidate edges)

### 03-Graphs/Traversal-and-Grids

- [DFSTree_Notes.md](03-Graphs/Traversal-and-Grids/DFSTree_Notes.md) - DFS tree notes
- [GraphDFS.cpp](03-Graphs/Traversal-and-Grids/GraphDFS.cpp) - Tree DFS skeleton (parent-tracking depth-first search)
- [GridCellHashing.cpp](03-Graphs/Traversal-and-Grids/GridCellHashing.cpp) - Grid Cell Hashing (map cell (i, j) to a single node id)
- [GridDFS.cpp](03-Graphs/Traversal-and-Grids/GridDFS.cpp) - Grid DFS / Flood Fill (4-directional)
- [GridDirections.cpp](03-Graphs/Traversal-and-Grids/GridDirections.cpp) - Grid Direction Arrays (4-neighbour, diagonal, knight moves)
- [GridGraphs.cpp](03-Graphs/Traversal-and-Grids/GridGraphs.cpp) - Grid Graph Toolkit (directions + bounds lambda + cell ids)

## 04-Trees

- [CentroidDecomposition.cpp](04-Trees/CentroidDecomposition.cpp) - Centroid Decomposition (centroid tree construction)
- [HLD.cpp](04-Trees/HLD.cpp) - Heavy-Light Decomposition (path -> O(log n) ranges) + lazy SegTree
- [HLD_V2.cpp](04-Trees/HLD_V2.cpp) - Heavy-Light Decomposition, all-in-one template (built-in SegTree)
- [LCA_BinaryLifting.cpp](04-Trees/LCA_BinaryLifting.cpp) - Lowest Common Ancestor by Binary Lifting (with Euler tin/tout)
- [LCA_BinaryLifting_V2.cpp](04-Trees/LCA_BinaryLifting_V2.cpp) - LCA by Binary Lifting, variant with long long k-th ancestor
- [MoOnTree.cpp](04-Trees/MoOnTree.cpp) - Mo's Algorithm on Tree Paths (core snippet, MEX of path colors)
- [MoOnTree_Mex.cpp](04-Trees/MoOnTree_Mex.cpp) - Mo's Algorithm on Tree Paths - full program (path MEX queries)

## 05-Flows-and-Matching

- [Dinic.cpp](05-Flows-and-Matching/Dinic.cpp) - Dinic's Maximum Flow (BFS level graph + blocking flow DFS)
- [HopcroftKarp.cpp](05-Flows-and-Matching/HopcroftKarp.cpp) - Hopcroft-Karp Maximum Bipartite Matching
- [Hungarian.cpp](05-Flows-and-Matching/Hungarian.cpp) - Hungarian Algorithm (min-cost assignment, Kuhn-Munkres)
- [MinCostMaxFlow.cpp](05-Flows-and-Matching/MinCostMaxFlow.cpp) - Min-Cost Max-Flow (successive shortest paths with SPFA + SLF)
- [PushRelabel.cpp](05-Flows-and-Matching/PushRelabel.cpp) - Push-Relabel Maximum Flow (highest-label selection, matrix form)

## 06-Strings

- [AhoCorasick.cpp](06-Strings/AhoCorasick.cpp) - Aho-Corasick Automaton (multi-pattern matching)
- [KMP.cpp](06-Strings/KMP.cpp) - Knuth-Morris-Pratt (prefix function / LPS array + matching)
- [KMP_Automaton.cpp](06-Strings/KMP_Automaton.cpp) - KMP Automaton (prefix-function transition table)
- [Manacher.cpp](06-Strings/Manacher.cpp) - Manacher's Algorithm (single array over 2n+1 centres)
- [Manacher_V2.cpp](06-Strings/Manacher_V2.cpp) - Manacher's Algorithm (compact two-array version, radii)
- [PolynomialRollingHash.cpp](06-Strings/PolynomialRollingHash.cpp) - Polynomial Rolling Hash (prefix hashes, single modulus)
- [SuffixArray.cpp](06-Strings/SuffixArray.cpp) - Suffix Array (O(n log n) prefix doubling) + Kasai LCP array
- [SuffixAutomaton.cpp](06-Strings/SuffixAutomaton.cpp) - Suffix Automaton (online construction, map transitions)

## 07-Number-Theory

### 07-Number-Theory/Factorization

- [FastTrialFactorization.cpp](07-Number-Theory/Factorization/FastTrialFactorization.cpp) - Prime Factorization by Trial Division (6k +- 1 wheel)
- [PollardRho.cpp](07-Number-Theory/Factorization/PollardRho.cpp) - Pollard's Rho Factorization (with Miller-Rabin), 64-bit
- [SieveFactorization.cpp](07-Number-Theory/Factorization/SieveFactorization.cpp) - Factorization with a Smallest-Prime-Factor Sieve

### 07-Number-Theory/GCD-and-Diophantine

- [ExtendedGCD.cpp](07-Number-Theory/GCD-and-Diophantine/ExtendedGCD.cpp) - Extended Euclidean Algorithm (Bezout coefficients)
- [LinearCongruence.cpp](07-Number-Theory/GCD-and-Diophantine/LinearCongruence.cpp) - Linear Congruence Solver  a*x = b (mod p)  via Extended GCD

### 07-Number-Theory/Modular-Arithmetic

- [FastPower.cpp](07-Number-Theory/Modular-Arithmetic/FastPower.cpp) - Binary (Fast) Modular Exponentiation
- [FastPower_V2.cpp](07-Number-Theory/Modular-Arithmetic/FastPower_V2.cpp) - Binary (Fast) Modular Exponentiation, modulus as parameter
- [ModInt.cpp](07-Number-Theory/Modular-Arithmetic/ModInt.cpp) - ModInt (modular integer wrapper struct)
- [ModularArithmetic.cpp](07-Number-Theory/Modular-Arithmetic/ModularArithmetic.cpp) - Modular Combinatorics Toolkit (factorials, nCr, Lucas,
- [ModularInverse_Recurrence.cpp](07-Number-Theory/Modular-Arithmetic/ModularInverse_Recurrence.cpp) - Modular Inverses of 1..p-1 in Linear Time (recurrence)
- [SumOfConsecutivePowers.cpp](07-Number-Theory/Modular-Arithmetic/SumOfConsecutivePowers.cpp) - Geometric Series Sum a^1 + a^2 + ... + a^k by Divide & Conquer
- [nCr_Loop.cpp](07-Number-Theory/Modular-Arithmetic/nCr_Loop.cpp) - nCr mod p by the Multiplicative Formula (no precomputation)

### 07-Number-Theory/Multiplicative-Functions

- [MobiusFunction.cpp](07-Number-Theory/Multiplicative-Functions/MobiusFunction.cpp) - Mobius Function Sieve
- [Phi_Precompute.cpp](07-Number-Theory/Multiplicative-Functions/Phi_Precompute.cpp) - Euler Totient Table via the Divisor-Sum Identity
- [Phi_Single.cpp](07-Number-Theory/Multiplicative-Functions/Phi_Single.cpp) - Euler Totient of a Single Number (trial division)
- [TotientFunction.cpp](07-Number-Theory/Multiplicative-Functions/TotientFunction.cpp) - Euler Totient Sieve (prime-product formula)

### 07-Number-Theory/Primes-and-Sieves

- [IsPrime.cpp](07-Number-Theory/Primes-and-Sieves/IsPrime.cpp) - Primality Test by Trial Division (6k +- 1 wheel)
- [LinearSieve.cpp](07-Number-Theory/Primes-and-Sieves/LinearSieve.cpp) - Linear Sieve (smallest prime factor + "last prime <= i" table)
- [LinearSieve_V2.cpp](07-Number-Theory/Primes-and-Sieves/LinearSieve_V2.cpp) - Linear Sieve (smallest prime factor), compact version
- [MillerRabin.cpp](07-Number-Theory/Primes-and-Sieves/MillerRabin.cpp) - Miller-Rabin Primality Test (deterministic bases, 64-bit)
- [SieveUpTo1e9.cpp](07-Number-Theory/Primes-and-Sieves/SieveUpTo1e9.cpp) - Fast Segmented Wheel Sieve up to 1e9 (min_25)
- [SimpleSieve.cpp](07-Number-Theory/Primes-and-Sieves/SimpleSieve.cpp) - Sieve of Eratosthenes storing the Smallest Prime Factor
- [SmallestPrimeFactor.cpp](07-Number-Theory/Primes-and-Sieves/SmallestPrimeFactor.cpp) - Smallest Prime Factor of a Single Number (trial division, 6k +- 1)

## 08-Linear-Algebra

- [GaussianElimination.cpp](08-Linear-Algebra/GaussianElimination.cpp) - Gaussian (Gauss-Jordan) Elimination modulo a prime
- [MatrixExponentiation.cpp](08-Linear-Algebra/MatrixExponentiation.cpp) - Matrix Exponentiation (square matrix struct, modular)
- [MatrixExponentiation_V2.cpp](08-Linear-Algebra/MatrixExponentiation_V2.cpp) - Matrix Exponentiation V2 (templated, rectangular matrices)
- [XorBasis.cpp](08-Linear-Algebra/XorBasis.cpp) - XOR Linear Basis (Gaussian elimination over GF(2))

## 09-Polynomials-and-Convolutions

- [FFT.cpp](09-Polynomials-and-Convolutions/FFT.cpp) - Fast Fourier Transform (complex doubles) - polynomial multiply
- [FFT_WithMod.cpp](09-Polynomials-and-Convolutions/FFT_WithMod.cpp) - Number Theoretic Transform, cp-algorithms style ("FFT with mod")
- [FWHT.cpp](09-Polynomials-and-Convolutions/FWHT.cpp) - Fast Walsh-Hadamard Transform (AND / OR / XOR convolution, mod)
- [FWHT_Convolution.cpp](09-Polynomials-and-Convolutions/FWHT_Convolution.cpp) - Fast Walsh-Hadamard Transform - exact (non-modular) convolution
- [NTT.cpp](09-Polynomials-and-Convolutions/NTT.cpp) - Number Theoretic Transform (KACTL style) + primitive root + CRT
- [XorConvolution.cpp](09-Polynomials-and-Convolutions/XorConvolution.cpp) - XOR Convolution of many 2-term polynomials / of intervals

## 10-DP-Optimization

- [ConvexHullTrick.cpp](10-DP-Optimization/ConvexHullTrick.cpp) - Dynamic Convex Hull Trick (Line Container, arbitrary insert / query order)
- [ConvexHullTrick_Fast.cpp](10-DP-Optimization/ConvexHullTrick_Fast.cpp) - Monotone Convex Hull Trick (deque, O(1) amortized) with count tie-break
- [LiChaoTree.cpp](10-DP-Optimization/LiChaoTree.cpp) - Li Chao Tree (dynamic, pointer-based, minimum of lines, with merge)
- [PersistentLiChaoTree.cpp](10-DP-Optimization/PersistentLiChaoTree.cpp) - Persistent Li Chao Tree (minimum of lines, every version kept)

## 11-Geometry

- [AngularSweep.cpp](11-Geometry/AngularSweep.cpp) - Angular Sweep + Binary Search (largest empty circle in a box)
- [ConvexHull.cpp](11-Geometry/ConvexHull.cpp) - Convex Hull (Andrew monotone chain) with KACTL-style Point
- [GeometryFullLibrary.cpp](11-Geometry/GeometryFullLibrary.cpp) - 2D Geometry Library on complex<long double> (points, lines,
- [Lines.cpp](11-Geometry/Lines.cpp) - Templated Lines / Segments / Rays and angular sorting (Line<F>)
- [Points.cpp](11-Geometry/Points.cpp) - Templated 2D Point / Vector primitives (Point<F>)
- [Polygons.cpp](11-Geometry/Polygons.cpp) - Templated Polygon toolkit (hull, point location, tangents,
