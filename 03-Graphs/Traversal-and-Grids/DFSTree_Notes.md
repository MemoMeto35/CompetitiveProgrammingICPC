# DFS Tree (notes)

## What it is
Run a DFS on an **undirected** graph and keep only the edges used to discover new
vertices: these *tree edges* form a spanning tree (forest). Every other edge is a
*back edge*.

Original note:

> back edges are always to an ancestor

That is the key property: in an undirected graph a non-tree edge always connects a
vertex to one of its ancestors in the DFS tree. There are **no cross edges**. (In a
directed graph this is false: forward and cross edges also exist.)

## Classical problems
- Bridges and articulation points (`low[v]` = highest ancestor reachable with one back edge)
  - see `../Connectivity/Bridges.cpp`, `../Connectivity/ArticulationPoints.cpp`
- 2-edge-connected components / bridge tree
- Strong orientation of an undirected graph (orient tree edges down, back edges up;
  possible iff the graph has no bridges)
- Finding any cycle, or a cycle of length >= k / path of length >= k (depth difference
  along a back edge gives the cycle length)
- Cactus graphs, odd-cycle detection (bipartite check through depth parity of back edges)

## How to play around with it
- Count back edges "passing over" a tree edge with a difference array on the tree:
  `cnt[v]++`, `cnt[ancestor]--`, then subtree sums. A tree edge with 0 covering back
  edges is a bridge.
- A back edge `(v, anc)` closes a cycle of length `dep[v] - dep[anc] + 1`.
- For edge-removal questions ("is the graph still bipartite / connected after deleting
  edge e?"), classify by how many odd / even back edges cover each tree edge.
- Watch out for multi-edges: skip the parent **edge id**, not the parent vertex.
- Deep recursion on n = 2e5+ paths: raise the stack limit or make the DFS iterative.
