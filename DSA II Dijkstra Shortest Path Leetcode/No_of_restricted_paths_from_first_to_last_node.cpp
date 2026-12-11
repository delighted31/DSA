/*There is an undirected weighted connected graph. You are given a positive integer n which denotes that the graph has n nodes labeled from 1 to n, and an array edges where each
 edges[i] = [ui, vi, weighti] denotes that there is an edge between nodes ui and vi with weight equal to weighti.

A path from node start to node end is a sequence of nodes [z0, z1, z2, ..., zk] such that z0 = start and
 zk = end and there is an edge between zi and zi+1 where 0 <= i <= k-1.

The distance of a path is the sum of the weights on the edges of the path. Let distanceToLastNode(x) denote
 the shortest distance of a path between node n and node x. A restricted path is a path that also satisfies that distanceToLastNode(zi) > distanceToLastNode(zi+1) where 0 <= i <= k-1.

Return the number of restricted paths from node 1 to node n. Since that number may be too large, return it 
modulo 109 + 7.*/

#include <iostream>     
#include <climits>      
using namespace std;    

const int MAX = 205;          // [04] fixed max nodes
const int INF = INT_MAX / 4;  // [05] "infinite" distance; divided to avoid overflow when adding
const int MOD = 1000000007;   // [06] modulus for the answer (1e9+7)

int  graphW[MAX][MAX];        // [07] adjacency matrix: graphW[u][v] = weight, or INF if no edge
int  distArr[MAX];            // [08] Dijkstra result: shortest distance from u to node n
bool visited[MAX];            // [09] marks nodes finalized by Dijkstra
long long ways[MAX];          // [10] DP table: number of restricted paths from u to n
int  parentNode[MAX];         // [11] optional: predecessor for Dijkstra relaxation (debug/trace)

void initGraph(int n) {                              // [12] zero/INF-initialize the adjacency matrix for 1..n
    for (int i = 1; i <= n; i++) {                   // [13] iterate rows
        for (int j = 1; j <= n; j++) {               // [14] iterate columns
            graphW[i][j] = (i == j) ? 0 : INF;       // [15] 0 on diagonal (self), INF elsewhere (no edge)
        }
    }
}

void addEdge(int u, int v, int w) {                  // [16] add/keep the lightest undirected edge between u and v
    if (w < graphW[u][v]) {                          // [17] if duplicate edges appear, keep smaller weight
        graphW[u][v] = w;                            // [18] set weight u→v
        graphW[v][u] = w;                            // [19] set weight v→u (undirected)
    }
}

int minDistance(int n) {                             // [20] pick the closest unvisited node for Dijkstra
    int best = -1;                                   // [21] index of best node not chosen yet
    int bestVal = INF;                               // [22] its current best distance value
    for (int i = 1; i <= n; i++) {                   // [23] scan all nodes
        if (!visited[i] && distArr[i] < bestVal) {   // [24] candidate: unvisited with smaller distance
            bestVal = distArr[i];                    // [25] remember its distance
            best = i;                                // [26] remember its index
        }
    }
    return best;                                     // [27] -1 if none available (unreachable remainder)
}

void dijkstra(int n, int src) {                      // [28] Dijkstra SSSP from node 'src' (we will pass src = n)
    for (int i = 1; i <= n; i++) {                   // [29] initialize arrays
        distArr[i] = INF;                            // [30] distance unknown → INF
        visited[i] = false;                          // [31] none finalized yet
        parentNode[i] = -1;                          // [32] no predecessors recorded yet
    }
    distArr[src] = 0;                                // [33] source has distance 0 to itself

    for (int step = 0; step < n - 1; step++) {       // [34] up to n-1 extractions (dense O(n^2) Dijkstra)
        int u = minDistance(n);                      // [35] choose closest unvisited node
        if (u == -1) break;                          // [36] stop if nothing reachable remains
        visited[u] = true;                           // [37] finalize u (shortest distance fixed)

        for (int v = 1; v <= n; v++) {               // [38] check all potential neighbors v
            if (!visited[v] &&                       // [39] must be unvisited
                graphW[u][v] != INF &&               // [40] must have an edge u→v
                distArr[u] != INF) {                 // [41] u must be reachable
                int cand = distArr[u] + graphW[u][v];// [42] candidate distance via u
                if (cand < distArr[v]) {             // [43] if strictly better, relax
                    distArr[v] = cand;               // [44] store improved distance
                    parentNode[v] = u;               // [45] record predecessor (optional for tracing)
                }
            }
        }
    }
}

void sortByDist(int idx[], int n) {                  // [46] selection-sort node indices by increasing distArr
    for (int i = 1; i <= n; i++) idx[i] = i;         // [47] idx[i] initially holds node id i
    for (int i = 1; i <= n; i++) {                   // [48] selection sort outer loop
        int best = i;                                // [49] assume current slot is best
        for (int j = i + 1; j <= n; j++) {           // [50] scan the tail portion
            if (distArr[idx[j]] < distArr[idx[best]])// [51] pick the smaller dist
                best = j;                            // [52] remember its index
        }
        int t = idx[i]; idx[i] = idx[best];          // [53] swap idx[i] with idx[best]
        idx[best] = t;                               // [54] finish the swap
    }
}

long long countRestrictedPaths(int n) {              // [55] DP over nodes sorted by increasing distance
    int order[MAX];                                  // [56] array to hold node order
    sortByDist(order, n);                            // [57] fill 'order' by increasing distArr
    for (int i = 1; i <= n; i++) ways[i] = 0;        // [58] clear DP table
    ways[n] = 1;                                     // [59] base: exactly one path from n to n

    for (int p = 1; p <= n; p++) {                   // [60] iterate nodes from closest to farthest
        int u = order[p];                            // [61] current node in that order
        if (distArr[u] == INF) continue;             // [62] unreachable nodes contribute nothing
        for (int v = 1; v <= n; v++) {               // [63] check all neighbors v
            if (graphW[u][v] != INF &&               // [64] must be an edge u→v
                distArr[v] < distArr[u]) {           // [65] restricted rule: strictly smaller distance
                ways[u] += ways[v];                  // [66] add number of paths from v to n
                if (ways[u] >= MOD) ways[u] %= MOD;  // [67] keep result within modulus
            }
        }
    }
    return ways[1] % MOD;                            // [68] answer: number of restricted paths from 1 to n
}

int pathStack[MAX];                                  // [69] scratch stack to print each path during DFS

void dfsListPaths(int u, int n, int depth) {         // [70] list all restricted paths from u to n
    pathStack[depth] = u;                            // [71] push current node into path stack
    if (u == n) {                                    // [72] reached destination: print the path
        for (int i = 0; i <= depth; i++) {           // [73] iterate through stored nodes
            if (i) cout << "->";                      // [74] print arrow between nodes
            cout << pathStack[i];                    // [75] print node id
        }
        cout << "\n";                                // [76] end this path line
        return;                                      // [77] backtrack
    }
    for (int v = 1; v <= n; v++) {                   // [78] explore neighbors
        if (graphW[u][v] != INF &&                   // [79] edge must exist
            distArr[v] < distArr[u]) {               // [80] must go strictly downhill in dist
            dfsListPaths(v, n, depth + 1);           // [81] recurse with next node and deeper path
        }
    }
}

int main() {                                       
   
    int n, m;                                        // [85] n = number of nodes (1..n), m = number of edges
    cin >> n >> m;                                   // [86] read n and m from input
    initGraph(n);                                    // [87] prepare adjacency matrix for 1..n

    for (int i = 0; i < m; i++) {                    // [88] read m undirected weighted edges
        int u, v, w;                                 // [89] endpoints and weight
        cin >> u >> v >> w;                          // [90] read one edge line
        addEdge(u, v, w);                            // [91] store it (keep minimal weight if duplicates)
    }

    dijkstra(n, n);                                  // [92] compute shortest distances *to n* (source = n)

    cout << "dist[u] = shortest distance from u to " << n << ":\n"; // [93] header before distances
    for (int u = 1; u <= n; u++) {                   // [94] print each node’s distance to n
        if (distArr[u] == INF)                       // [95] unreachable?
            cout << "u=" << u << " : INF\n";         // [96] print INF
        else
            cout << "u=" << u << " : " << distArr[u] << "\n"; // [97] print numeric distance
    }

    long long ans = countRestrictedPaths(n);         // [98] DP to count restricted paths using distArr

    cout << "\nRestricted paths (strictly decreasing dist):\n"; // [99] header before listing paths
    if (distArr[1] == INF) {                         // [100] if source 1 cannot reach n at all
        cout << "(none; node 1 cannot reach " << n << ")\n"; // [101] report none
    } else {
        dfsListPaths(1, n, 0);                       // [102] enumerate and print every restricted path
    }

    cout << "\nTotal restricted paths from 1 to " << n << " = " << ans << "\n"; // [103] final count
    return 0;                                        // [104] successful program termination
}
