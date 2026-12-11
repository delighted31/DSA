/*There are n cities connected by some number of flights. You are given an array flights where
 flights[i] = [fromi, toi, pricei] indicates that there is a flight from city fromi to city toi with cost pricei.

You are also given three integers src, dst, and k, return the cheapest price from src to dst with at most k stops.
 If there is no such route, return -1.*/


#include <iostream>   
#include <climits>    
using namespace std; 

// [05] ---- Constants ----
const int MAXN = 200;    // [06] max number of cities (vertices) we will allow
const int MAXE = 5000;   // [07] max number of flights (edges) we will allow
const int INF  = INT_MAX;// [08] represent "no known cost yet"

// [09] ---- Edge structure (directed, with price) ----
struct Edge {           
    int u;        // [11] from city u
    int v;        // [12] to city v
    int w;        // [13] price of the flight u -> v
};

// [14] ---- Storage for edges ----
Edge edges[MAXE];      // [15] flight list
int  E = 0;           // [16] how many edges actually stored

// [17] ---- Add one directed edge u->v with price w ----
void addEdge(int u, int v, int w) {        
    edges[E].u = u;                       
    edges[E].v = v;                      
    edges[E].w = w;                        
    E++;                                   
}

// [23] ---- K+1-layer Bellman–Ford (Cheapest Flights Within K Stops) ----
//       n   = number of cities (0..n-1)
//       src = start city
//       dst = target city
//       K   = maximum stops (thus at most K+1 edges)
//       returns cheapest price, or -1 if impossible within the stop limit
int cheapestWithKStops(int n, int src, int dst, int K) {  
    // [25] We keep two distance arrays:
    //      prev[v] = best cost to v using <= t-1 edges (previous layer)
    //      cur[v]  = best cost to v using <= t   edges (current layer)
    int prev[MAXN];                                     
    int cur [MAXN];                                

    // [28] Initialize both arrays to INF
    for (int i = 0; i < n; ++i) {                        
        prev[i] = INF;                                    
        cur[i]  = INF;                                 
    }
    prev[src] = 0;               // [32] 0 cost to start

    // [33] Run exactly (K+1) rounds.
    //      After t-th round, we have considered all paths with up to t edges.
    for (int t = 1; t <= K + 1; ++t) {                   
        // [35] Start this layer as a copy of previous (allow "≤ t-1 edges" results)
        for (int i = 0; i < n; ++i) cur[i] = prev[i];     

        // [37] Try relaxing every edge once (classic Bellman–Ford relaxation)
        for (int e = 0; e < E; ++e) {                     
            int u = edges[e].u;                            
            int v = edges[e].v;                          
            int w = edges[e].w;                           
            if (prev[u] != INF &&              // [42] only if u was reachable in ≤ t-1 edges
                prev[u] + w < cur[v]) {       // [43] found a cheaper cost using exactly one more edge
                cur[v] = prev[u] + w;          // [44] update this layer's best for v
            }
        }

        // [45] Move "cur" to "prev" for next round (advance the layer)
        for (int i = 0; i < n; ++i) prev[i] = cur[i];    
    }

    // [47] After K+1 rounds, prev[dst] is min cost using ≤ K+1 edges.
    if (prev[dst] == INF) return -1;          // [48] unreachable within stop cap
    return prev[dst];                         // [49] cheapest price
}

// [50] ---- Main: read input, run algorithm, print answer ----
// Input format (simple):
//   n m
//   m lines of: u v price
//   src dst K
// Example:
//   4 5
//   0 1 100
//   1 2 100
//   2 0 100
//   1 3 600
//   2 3 200
//   0 3 1
int main() {                                            
    int n, m;                                          
    cin >> n >> m;                                   

    // [54] basic guard against overflow of our fixed arrays
    if (n > MAXN || m > MAXE) {                            
        cout << "Input too large for fixed array limits.\n"; 
        return 0;                                         
    }

    // [58] Read m flights and store as edges
    for (int i = 0; i < m; ++i) {                         
        int u, v, w;                                     
        cin >> u >> v >> w;                              
        addEdge(u, v, w);                               
    }

    int src, dst, K;                                     
    cin >> src >> dst >> K;                              

    int ans = cheapestWithKStops(n, src, dst, K);      
    cout << ans << "\n";                                
    return 0;                                             
}
