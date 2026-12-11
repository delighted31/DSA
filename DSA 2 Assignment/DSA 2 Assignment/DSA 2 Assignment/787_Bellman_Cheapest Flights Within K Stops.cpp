/*There are n cities connected by some number of flights. You are given an array flights where
 flights[i] = [fromi, toi, pricei] indicates that there is a flight from city fromi to city toi with cost pricei.

You are also given three integers src, dst, and k, return the cheapest price from src to dst with at most k stops.
 If there is no such route, return -1.*/


#include <iostream>   
#include <climits>    
using namespace std; 

const int MAXN = 200;   //max number of cities (vertices) we will allow
const int MAXE = 5000;  //max number of flights (edges) we will allow
const int INF = INT_MAX; //represent "no known cost yet"

//Edge structure (directed, with price)
struct Edge {           
    int u;   //  from city u
    int v;  //  to city v
    int w;   //  price of the flight u -> v
};

//Storage for edges 
Edge edges[MAXE];    //flight list
int  E = 0;    //how many edges actually stored

//Add one directed edge u->v with price w
void addEdge(int u, int v, int w) {        
    edges[E].u = u;                       
    edges[E].v = v;                      
    edges[E].w = w;                        
    E++;                                   
}

//K+1-layer Bellman–Ford (Cheapest Flights Within K Stops)
//n = number of cities (0..n-1)
//src = start city
//dst = target city
//K = maximum stops (thus at most K+1 edges)
//returns cheapest price, or -1 if impossible within the stop limit
int cheapestWithKStops(int n, int src, int dst, int K) {  
    //We keep two distance arrays:
    //prev[v] = best cost to v using <= t-1 edges (previous layer)
    //cur[v] = best cost to v using <= t   edges (current layer)
    int prev[MAXN];                                     
    int cur [MAXN];                                

    //Initialize both arrays to INF
    for (int i = 0; i < n; ++i) {                        
        prev[i] = INF;                                    
        cur[i] = INF;                                 
    }
    prev[src] = 0;    //0 cost to start

    //Run exactly (K+1) rounds.
    //After t-th round, we have considered all paths with up to t edges.
    for (int t = 1; t <= K + 1; ++t) {                   
        //Start this layer as a copy of previous (allow "≤ t-1 edges" results)
        for (int i = 0; i < n; ++i) 
        cur[i] = prev[i];     

        //Try relaxing every edge once, Bellman–Ford relaxation
        for (int e = 0; e < E; ++e) {                     
            int u = edges[e].u;                            
            int v = edges[e].v;                          
            int w = edges[e].w;                           
            if (prev[u] != INF &&      //only if u was reachable in ≤ t-1 edges
                prev[u] + w < cur[v]) {   //found a cheaper cost using exactly one more edge
                cur[v] = prev[u] + w;  //update this layer's best for v
            }
        }

        //Move "cur" to "prev" for next round (advance the layer)
        for (int i = 0; i < n; ++i)
         prev[i] = cur[i];    
    }

    //After K+1 rounds, prev[dst] is min cost using ≤ K+1 edges.
    if (prev[dst] == INF) 
    return -1;   //unreachable within stop cap
    return prev[dst];     //cheapest price
}

//Input format (simple):
//n m
//m lines of: u v price
//src dst K
//Example:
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

    //basic guard against overflow of our fixed arrays
    if (n > MAXN || m > MAXE) {                            
        cout << "Input too large for fixed array limits.\n"; 
        return 0;                                         
    }

    //Read m flights and store as edges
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
