/*You are given a network of n nodes, labeled from 1 to n. You are also given times, a list of travel times as 
directed edges times[i] = (ui, vi, wi), where ui is the source node, vi is the target node, and wi is the time 
it takes for a signal to travel from source to target.

We will send a signal from a given node k. Return the minimum time it takes for all the n nodes to receive the 
signal. If it is impossible for all the n nodes to receive the signal, return -1.*/


#include <iostream>     
#include <climits>      
using namespace std;    

// [05] --- Limits & sentinels ---
const int MAXN = 505;           // [06] supports up to 500 nodes (1..n)
const int INF  = INT_MAX / 4;   // [07] big number, but safe for addition (avoid overflow)

// [08] --- Global storage (no vector) ---
int G[MAXN][MAXN];         // [09] adjacency matrix; G[u][v] = weight of edge u->v (INF if none)
int distArr[MAXN];         // [10] distArr[v] = best known distance from source to v
bool used[MAXN];           // [11] used[v] = whether v has been finalized (picked) in Dijkstra

// [12] --- Initialize graph with INF; diagonal 0 ---
void initGraph(int n) {                      
    for (int i = 1; i <= n; ++i) {              
        for (int j = 1; j <= n; ++j) {        
            G[i][j] = (i == j) ? 0 : INF;       // [16] 0 on self, INF otherwise
        }
    }
}

// [17] --- Add a directed edge u -> v with weight w (keep the smallest if duplicates appear) ---
void addDirectedEdge(int u, int v, int w) {    
    if (w < G[u][v]) 
    G[u][v] = w;          // [19] store minimal weight for duplicates
}

// [20] --- Pick the un-used vertex with minimum dist (linear scan, O(n)) ---
int pickMinVertex(int n) {              
    int best = -1;                      // [22] index of candidate
    int bestDist = INF;                 // [23] smallest distance seen so far
    for (int v = 1; v <= n; ++v) {         
        if (!used[v] && distArr[v] < bestDist) { // [25] only among not finalized
            bestDist = distArr[v];            
            best = v;                      
        }
    }
    return best;                             
}

// [29] --- Dijkstra from source 'src' on directed, non-negative weighted graph (O(n^2)) ---
void dijkstra(int src, int n) {                 
    // [31] Set initial distances and flags
    for (int i = 1; i <= n; ++i) {            
        distArr[i] = INF;                    
        used[i] = false;                     
    }
    distArr[src] = 0;                            // [35] source distance = 0

    // [36] Repeat up to n times: each iteration finalizes one vertex
    for (int iter = 1; iter <= n; ++iter) {     
        int u = pickMinVertex(n);                // [38] pick closest unfinalized vertex
        if (u == -1) break;                      // [39] no more reachable vertices
        used[u] = true;                          // [40] finalize u

        // [41] Relax edges u -> v for all v
        for (int v = 1; v <= n; ++v) {           
            if (G[u][v] == INF) continue;        // [43] no edge u->v
            if (distArr[u] + G[u][v] < distArr[v]) { // [44] shorter path found?
                distArr[v] = distArr[u] + G[u][v];   // [45] update best distance to v
            }
        }
    }
}

// [46] --- Compute network delay time: max(dist) if all reached; else -1 ---
int networkDelayTime(int n, int src) {         
    int maxTime = 0;                             // [48] track latest arrival
    for (int i = 1; i <= n; ++i) {              
        if (distArr[i] == INF) return -1;        // [50] some node unreachable
        if (distArr[i] > maxTime) maxTime = distArr[i]; 
    }
    return maxTime;                            
}

// [53] --- Main: read console input, run Dijkstra, print answer ---
int main() {                                   

    int m, n, k;                               
    // Input format:
    // m n k
    // m lines of: u v w
    if (!(cin >> m >> n >> k)) {               
       cout << "Invalid input\n";           
       return 0;                                
    }        

    initGraph(n);                                
    for (int i = 0; i < m; ++i) {            
        int u, v, w;                          
        cin >> u >> v >> w;                    
        addDirectedEdge(u, v, w);            
    }

    dijkstra(k, n);                          
    int ans = networkDelayTime(n, k);         
    cout << ans << "\n";                     
    return 0;                                 
}
