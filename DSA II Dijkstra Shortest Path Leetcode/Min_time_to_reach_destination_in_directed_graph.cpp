/*You are given an integer n and a directed graph with n nodes labeled from 
0 to n - 1. This is represented by a 2D array edges, where 
edges[i] = [ui, vi, starti, endi] indicates an edge from node ui to vi
 that can only be used at any integer time t such that starti <= t <= endi.

You start at node 0 at time 0.

In one unit of time, you can either:

Wait at your current node without moving, or
Travel along an outgoing edge from your current node if the current time
 t satisfies starti <= t <= endi.
Return the minimum time required to reach node n - 1. If it is impossible, return -1*/


#include <iostream>                 
#include <climits>                   
using namespace std;                

// [05] ---------------- Limits & "infinity" ----------------
const int MAXN = 500;               // [06] max nodes we will support
const int MAXE = 10000;             // [07] max directed edges
const int INF  = INT_MAX / 4;       // [08] a very large time, safe from overflow

// [09] ----------- Adjacency (forward-star, no vector) ------------
int headArr[MAXN];                  // [10] headArr[u] = first edge index out of u, -1 if none
int toArr[MAXE];                    // [11] destination vertex of edge id
int startArr[MAXE];                 // [12] time window start for edge id
int endArr[MAXE];                   // [13] time window end   for edge id
int nextArr[MAXE];                  // [14] next edge id from the same u
int edgeCnt = 0;                    // [15] number of edges inserted

// [16] ---------------- Dijkstra storage -------------------
int distArr[MAXN];                  // [17] earliest known arrival time to each node
int parentArr[MAXN];                // [18] for optional path reconstruction (-1 = none)
bool usedArr[MAXN];                 // [19] whether the node is finalized (popped)

// [20] --------------- Graph init & edge add ---------------
void init_graph(int n) {            // [21] set heads to -1 meaning "no edges yet"
    for (int i = 0; i < n; ++i) headArr[i] = -1;   
    edgeCnt = 0;                                    
}
void add_edge(int u, int v, int s, int e) {            // [24] add directed edge u -> v with window [s,e]
    toArr[edgeCnt]    = v;                          
    startArr[edgeCnt] = s;                         
    endArr[edgeCnt]   = e;                        
    nextArr[edgeCnt]  = headArr[u];                    // [28] link into u's list
    headArr[u]        = edgeCnt;                       // [29] new head is this edge
    ++edgeCnt;                                     
}

// [31] ----------------- Pick min-time unvisited node -----------------
int pick_min(int n) {                                   // [32] linear scan (no priority_queue)
    int best = -1;                                    
    int bestTime = INF;                              
    for (int i = 0; i < n; ++i) {                     
        if (!usedArr[i] && distArr[i] < bestTime) {   
            bestTime = distArr[i];                    
            best = i;                               
        }
    }
    return best;                                    
}

// [40] -------------------- Dijkstra core --------------------
void dijkstra_earliest(int n) {                         // [41] source is 0; target is n-1
    for (int i = 0; i < n; ++i) {                       // [42] init arrays
        distArr[i] = INF;                            
        usedArr[i] = false;                          
        parentArr[i] = -1;                         
    }
    distArr[0] = 0;                                     // [46] start at node 0 at time 0

    for (int it = 0; it < n; ++it) {                    // [47] at most n rounds
        int u = pick_min(n);                            // [48] take the node with smallest current time
        if (u == -1 || distArr[u] == INF) break;        // [49] nothing reachable remains
        if (u == n - 1) break;                          // [50] reached destination with minimum time
        usedArr[u] = true;                              // [51] finalize u

        // [52] relax all outgoing edges u -> v with time window [s,e]
        for (int e = headArr[u]; e != -1; e = nextArr[e]) {  
            int v = toArr[e];                              
            int s = startArr[e];                        
            int w = endArr[e];                             

            int t = distArr[u];                             // [57] we are at u at earliest time t
            if (t == INF) continue;                         // [58] unreachable safeguard

            int depart = (t > s) ? t : s;                   // [59] cannot leave before window opens
            if (depart <= w) {                              // [60] edge is usable at some integer time
                int arrive = depart + 1;                    // [61] traversing takes exactly 1 unit
                if (arrive < distArr[v]) {                  // [62] found a better (earlier) arrival
                    distArr[v] = arrive;                    
                    parentArr[v] = u;                      
                }
            }
        }
    }
}

// [65] ----------------- Optional: print path -----------------
void print_path(int v) {                              
    if (v == -1) return;                               
    if (parentArr[v] == -1) { cout << v; return; }      
    print_path(parentArr[v]);                           
    cout << " -> " << v;                              
}


int main() {
    // [72] ----- Input format -----
    // First line: n m
    // Next m lines: u v start end   (directed edge u->v usable at integer t in [start, end])
    //
    // Sample you can paste (matches Example 2):
    // 4 4
    // 0 1 0 3
    // 1 3 7 8
    // 0 2 1 5
    // 2 3 4 7

    int n, m;                          
    if (!(cin >> n >> m)) return 0;     // [74] read number of nodes and edges
    init_graph(n);                      // [75] prepare adjacency heads

    for (int i = 0; i < m; ++i) {       // [76] read all directed edges
        int u, v, s, e;                
        cin >> u >> v >> s >> e;       
        add_edge(u, v, s, e);           
    }

    dijkstra_earliest(n);               // [80] run earliest-arrival Dijkstra from node 0

    if (distArr[n - 1] >= INF) {        // [81] destination unreachable?
        cout << -1 << "\n";             // [82] print -1
    } else {
        cout << distArr[n - 1] << "\n"; // [83] print minimal time to reach node n-1
        // (Optional) uncomment to see path:
        // print_path(n - 1); cout << "\n";
    }
    return 0;                         
}
