/*You are in a city that consists of n intersections numbered from 0 to n - 1 with bi-directional roads between some intersections. The inputs are generated such that you can reach any intersection from
 any other intersection and that there is at most one road between any two intersections.

You are given an integer n and a 2D integer array roads where roads[i] = [ui, vi, timei] means that there
 is a road between intersections ui and vi that takes timei minutes to travel. You want to know in how 
 many ways you can travel from intersection 0 to intersection n - 1 in the shortest amount of time.

Return the number of ways you can arrive at your destination in the shortest amount of time. Since the answer
 may be large, return it modulo 109 + 7.*/


#include <iostream>         
#include <climits>           
#include <cstring>          
using namespace std;        

const int MAX = 205;              
const int INF = INT_MAX;      // [08] a huge "infinity" for long long distances
const int MOD = 1000000007;        // [09] modulus required by the problem

// [10] ---- Graph storage: adjacency matrix (no vector) ----
int G[MAX][MAX];                // [11] G[i][j] = travel time between i and j, or INF if no road

// [12] ---- Dijkstra state ----
int distArr[MAX];               // [13] distArr[v] = best (shortest) time found so far to reach v
int waysArr[MAX];              // [14] waysArr[v] = number of shortest-time paths to v (mod MOD)
bool done[MAX];                 // [15] done[v] = true once we "finalize" v (its shortest time fixed)

// [16] ---- Initialize the adjacency matrix ----
void initGraph(int n) {                                  
    for (int i = 0; i < n; ++i) {                        
        for (int j = 0; j < n; ++j) {                     
            G[i][j] = (i == j) ? 0 : INF;         // [20] 0 on diagonal, INF elsewhere
        }                                               
    }                                                    
}                                                     

// [24] ---- Add an undirected edge u <-> v with weight w ----
void addEdge(int u, int v, int w) {              
    if (w < G[u][v]) {                         // [26] keep the smallest if duplicates appear
        G[u][v] = w;                         // [27] set u->v
        G[v][u] = w;                          // [28] set v->u (undirected)
    }                                                 
}                                                   

// [31] ---- Pick the unfinalized node with minimum dist ----
int argmin(int n) {                                
    int best = INF;                                 // [33] best distance seen so far
    int idx = -1;                                         // [34] index of node with that best distance
    for (int i = 0; i < n; ++i) {                    
        if (!done[i] && distArr[i] < best) {              // [36] consider only not-done nodes
            best = distArr[i];                          
            idx  = i;                                   
        }                                              
    }                                                   
    return idx;                                        
}                                                    

// [43] ---- Dijkstra with path counting from src=0 to all ----
void dijkstra_count(int n) {                            
    for (int i = 0; i < n; ++i) {                      
        distArr[i] = INF;                                 // [46] initialize distances to INF
        waysArr[i] = 0;                                   // [47] no known ways yet
        done[i] = false;                               // [48] nothing finalized initially
    }                                                
    distArr[0] = 0;                                       // [50] distance to source (node 0) is 0
    waysArr[0] = 1;                                       // [51] exactly one way to be at source: stay there

    for (int iter = 0; iter < n; ++iter) {                // [52] up to n iterations to finalize all nodes
        int u = argmin(n);                                // [53] pick the closest unfinished node
        if (u == -1) break;                               // [54] no reachable nodes remain
        done[u] = true;                                   // [55] u's shortest distance is now fixed

        for (int v = 0; v < n; ++v) {                     // [56] try to relax every neighbor v of u
            int w = G[u][v];                        // [57] edge weight u<->v (INF if no edge)
            if (w == INF) continue;                       // [58] skip non-neighbors
            if (done[v]) continue;                        // [59] skip already-finalized nodes

            int cand = distArr[u] + w;              // [60] candidate distance to v via u
            if (cand < distArr[v]) {                      // [61] strictly shorter path found
                distArr[v] = cand;                        // [62] record the new best distance
                waysArr[v] = waysArr[u];                  // [63] all shortest ways to v now equal ways to u
            } else if (cand == distArr[v]) {              // [64] another shortest path found
                waysArr[v] += waysArr[u];                 // [65] add the number of ways through u
                if (waysArr[v] >= MOD)                    // [66] keep within modulus
                    waysArr[v] -= MOD;                  
            }                                          
        }                                              
    }                                                  
}                                                     

// [72] ---- Main: read input, run algorithm, print answer ----
// Input format (simple, console):
// n m
// u v time
// u v time
// ...
// (0-based nodes, undirected roads, time > 0)
int main() {                                             

    int n, m;                                             // [76] number of nodes and roads
    if (!(cin >> n >> m)) return 0;                       // [77] read n and m; exit if no input
    initGraph(n);                                         // [78] prepare adjacency matrix

    for (int i = 0; i < m; ++i) {                         // [79] read m edges
        int u, v; int t;                            // [80] endpoints and travel time
        cin >> u >> v >> t;                             
        addEdge(u, v, t);                                 // [82] insert undirected edge
    }                                                  

    dijkstra_count(n);                                    // [84] compute shortest times + ways from 0
    cout << (waysArr[n - 1] % MOD) << "\n";               // [85] print number of shortest-time ways to node n-1
    return 0;                                          
}                                                      
