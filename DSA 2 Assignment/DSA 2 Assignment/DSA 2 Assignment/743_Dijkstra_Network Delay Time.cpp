/*You are given a network of n nodes, labeled from 1 to n. You are also given times, a list of travel times as 
directed edges times[i] = (ui, vi, wi), where ui is the source node, vi is the target node, and wi is the time 
it takes for a signal to travel from source to target.

We will send a signal from a given node k. Return the minimum time it takes for all the n nodes to receive the 
signal. If it is impossible for all the n nodes to receive the signal, return -1.*/


#include <iostream>     
#include <climits>      
using namespace std;    
const int MAXN = 505;      
const int INF  = INT_MAX;   
int G[MAXN][MAXN];   //adjacency matrix; G[u][v] = weight of edge u->v (INF if none)
int distArr[MAXN];  //distArr[v] = best known distance from source to v
bool used[MAXN];    //used[v] = whether v has been finalized (picked) in Dijkstra

//Initialize graph with INF; diagonal 0 
void initGraph(int n) {                      
    for (int i = 1; i <= n; ++i) {              
        for (int j = 1; j <= n; ++j) {        
            G[i][j] = (i == j) ? 0 : INF;   //0 on self, INF otherwise
        }
    }
}

//Add a directed edge u -> v with weight w (keep the smallest if duplicates appear)
void addDirectedEdge(int u, int v, int w) {    
    if (w < G[u][v]) 
    G[u][v] = w;    //store minimal weight for duplicates
}

//Pick the un-used vertex with minimum dist (linear scan, O(n)) 
int pickMinVertex(int n) {              
    int best = -1;   //index of candidate
    int bestDist = INF;  //smallest distance seen so far
    for (int v = 1; v <= n; ++v) {         
        if (!used[v] && distArr[v] < bestDist) { //only among not finalized
            bestDist = distArr[v];            
            best = v;                      
        }
    }
    return best;                             
}

//Dijkstra from source 'src' on directed, non-negative weighted graph
void dijkstra(int src, int n) {                 
    //Set initial distances and flags
    for (int i = 1; i <= n; ++i) {            
        distArr[i] = INF;                    
        used[i] = false;                     
    }
    distArr[src] = 0;  //source distance = 0

    //Repeat up to n times: each iteration finalizes one vertex
    for (int iter = 1; iter <= n; ++iter) {     
        int u = pickMinVertex(n);     //pick closest unfinalized vertex
        if (u == -1)
         break;        //no more reachable vertices
        used[u] = true;      //finalize u

        //Relax edges u -> v for all v
        for (int v = 1; v <= n; ++v) {           
            if (G[u][v] == INF) 
            continue;    //no edge u->v
            if (distArr[u] + G[u][v] < distArr[v]) { //shorter path found?
                distArr[v] = distArr[u] + G[u][v];  //update best distance to v
            }
        }
    }
}

//Compute network delay time: max(dist) if all reached; else -1 
int networkDelayTime(int n, int src) {         
    int maxTime = 0;  //track latest arrival
    for (int i = 1; i <= n; ++i) {              
        if (distArr[i] == INF) 
        return -1;   //some node unreachable
        if (distArr[i] > maxTime)
         maxTime = distArr[i]; 
    }
    return maxTime;                            
}

int main() {                                   

    int m, n, k;                               
    //Input format:
    //m n k
    //m lines of: u v w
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
