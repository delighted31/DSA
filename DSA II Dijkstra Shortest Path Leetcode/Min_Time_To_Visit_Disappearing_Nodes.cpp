/*There is an undirected graph of n nodes. You are given a 2D array edges, where edges[i] = [ui, vi, lengthi]
 describes an edge between node ui and node vi with a traversal time of lengthi units.

Additionally, you are given an array disappear, where disappear[i] denotes the time when the node i disappears
 from the graph and you won't be able to visit it.

Note that the graph might be disconnected and might contain multiple edges.

Return the array answer, with answer[i] denoting the minimum units of time required to reach node i from node 0.
 If node i is unreachable from node 0 then answer[i] is -1.*/


#include <iostream>     
#include <climits>     
using namespace std;    

// [05] --- Constants ---
const int MAX = 1000;   // [06] max nodes we support (adjust if needed)
const int INF = INT_MAX;// [07] sentinel "no distance yet"

// [08] --- Global graph & helpers (adjacency matrix, parents) ---
int graph[MAX][MAX];    // [09] graph[u][v] = weight, or INF if no edge
int parentArr[MAX];     // [10] parentArr[v] = previous node on shortest valid path
int disappear[MAX];     // [11] deadline for each node (must arrive strictly before)
int distArr[MAX];       // [12] best known arrival time from source
bool visited[MAX];      // [13] finalized flag in Dijkstra

// [14] --- Initialize graph to 0 on diagonal, INF elsewhere ---
void initGraph(int n) {                              
    for (int i = 0; i < n; ++i) {                    
        for (int j = 0; j < n; ++j) {                  
            graph[i][j] = (i == j) ? 0 : INF;          // [18] self = 0, others = INF
        }
    }
}

// [19] --- Add undirected edge, keep the minimum weight if multiples appear ---
void addEdge(int u, int v, int w) {                  
    if (w < graph[u][v]) graph[u][v] = w;              // [21] better u->v
    if (w < graph[v][u]) graph[v][u] = w;              // [22] better v->u
}

// [23] --- Pick the closest unvisited node (O(n) scan, no heap) ---
int minDistance(int n) {                            
    int best = -1;                                     // [25] index of best node so far
    int bestVal = INF;                                 // [26] its current distance
    for (int i = 0; i < n; ++i) {                     
        if (!visited[i] && distArr[i] < bestVal) {     // [28] choose smallest dist among unvisited
            bestVal = distArr[i];                     
            best = i;                                
        }
    }
    return best;                                       // [31] -1 means no reachable node left
}

// [32] --- Dijkstra with "deadline" pruning ---
//       Rule: we can use/expand a node only if arrival < disappear[node].
//       Also, we only relax to v if newTime < disappear[v].
void dijkstraWithDeadlines(int src, int n) {          
    // [34] init distances, visited flags, parents
    for (int i = 0; i < n; ++i) {                    
        distArr[i] = INF;                           
        visited[i] = false;                        
        parentArr[i] = -1;                         
    }
    distArr[src] = 0;                 // [39] start at time 0

    // [40] main O(n^2) loop
    for (int iter = 0; iter < n; ++iter) {          
        int u = minDistance(n);                        // [42] closest unvisited node
        if (u == -1) break;                            // [43] none reachable
        visited[u] = true;                             // [44] finalize u

        // [45] If we reached u too late (arrival >= deadline), we cannot expand from it.
        if (distArr[u] >= disappear[u]) {              
            continue;                           // [47] skip relaxing neighbors
        }

        // [48] relax all neighbors v
        for (int v = 0; v < n; ++v) {                  
            if (visited[v]) continue;                  // [50] finalized -> skip
            if (graph[u][v] == INF) continue;          // [51] no edge -> skip
            if (distArr[u] == INF) continue;           // [52] should not happen once u chosen

            int nt = distArr[u] + graph[u][v];         // [53] candidate arrival time to v
            // [54] only accept if it beats current best AND arrives before v disappears
            if (nt < distArr[v] && nt < disappear[v]) {
                distArr[v] = nt;                       // [56] improve best time
                parentArr[v] = u;                      // [57] remember path
            }
        }
    }

    // [58] source always counts as 0 in the answer (even if it disappears at t=0, we start there)
    distArr[src] = 0;                              
}

// [60] --- Main: read input, run, print answers ---
/*n m
u v w      (m lines, 0-indexed, undirected)
...
disappear[0] disappear[1] ... disappear[n-1]
*/
int main() {                                           
   
    int n, m;                             // [64] n = nodes, m = edges
    cin >> n >> m;                      // [65] read sizes
    initGraph(n);                          // [66] prepare matrix

    for (int i = 0; i < m; ++i) {                  
        int u, v, w;                              
        cin >> u >> v >> w;          // [69] 0-indexed endpoints + weight
        addEdge(u, v, w);             // [70] undirected with min weight
    }
    for (int i = 0; i < n; ++i) {                   
        cin >> disappear[i];                // [72] deadlines
    }

    dijkstraWithDeadlines(0, n);             // [73] run from node 0

    // [74] print answers: distance if reachable, else -1
    for (int i = 0; i < n; ++i) {                   
        if (distArr[i] == INF) cout << -1;           
        else   cout << distArr[i];  
        if (i + 1 < n) cout << ' ';              // [78] space-separated
    }
    cout << "\n";                                     
    return 0;                                       
}
