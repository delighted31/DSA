#include <iostream>   
#include <climits>    
using namespace std;  

// [05] ---- Constants ----
const int MAX = 100;     //  max vertices and also array bounds used below
const int INF = INT_MAX; //  represent "no distance yet" (practically infinite)

// [08] ---- Edge structure ----
struct Edge {       //  store a directed edge u -> v with weight w
    int u, v, w;     //  u = start, v = end, w = weight (can be negative)
};

// [11] ---- Storage for edges and parent links ----
Edge edges[MAX];      //  list of edges (simple fixed-size array for demo)
int  parent[MAX];     //  parent[v] = previous vertex on best-known path to v
int  edgeCount = 0;   //  how many edges are currently stored

// [15] ---- Add a directed edge u -> v with weight w ----
void addEdge(int u, int v, int w) {  
    edges[edgeCount].u = u;      // fill u
    edges[edgeCount].v = v;      // fill v
    edges[edgeCount].w = w;      // fill w
    edgeCount++;                 // increment edge counter
}

// [21] ---- Print path from source to 'dest' using parent[] chain ----
//        This prints nodes in order: src ... dest.
void printPath(int dest) {              
    if (parent[dest] == -1) {       //  base: reached a node with no parent
        cout << dest << " ";        //  print this node (source or isolated)
        return;                          
    }
    printPath(parent[dest]);        // first print the path up to the parent
    cout << dest << " ";            //  then print this node
}

// [28] ---- Bellman–Ford: single-source shortest paths (handles negative weights) ----
//        n  = number of vertices, labeled 0..n-1
//        src = source vertex
void bellmanFord(int n, int src) {            
    int dist[MAX];         // dist[v] = best-known distance from src to v

    // [31] Initialize distances and parents
    for (int i = 0; i < n; i++) {     
        dist[i]   = INF;       //  unknown distances start at INF
        parent[i] = -1;        //  -1 means "no predecessor yet"
    }
    dist[src] = 0;             // source distance is 0 by definition

    // [36] Relax all edges exactly (n-1) times
    //      After i-th pass, all shortest paths with <= i edges are correct.
    for (int i = 1; i <= n - 1; i++) {            //  repeat passes
        for (int j = 0; j < edgeCount; j++) {     //  scan every edge (u -> v, weight w)
            int u = edges[j].u;                  
            int v = edges[j].v;                  
            int w = edges[j].w;               

            if (dist[u] != INF &&            //  only relax if u is reachable
                dist[u] + w < dist[v]) {     //  found a strictly shorter path to v?
                dist[v]   = dist[u] + w;     //  update distance
                parent[v] = u;               //  remember best predecessor
            }
        }
    }

    // [46] One more pass: detect negative-weight cycles reachable from src
    for (int j = 0; j < edgeCount; j++) {        
        int u = edges[j].u;                       
        int v = edges[j].v;                       
        int w = edges[j].w;                       
        if (dist[u] != INF && dist[u] + w < dist[v]) {   // if we can still relax...
            cout << "Graph contains a negative weight cycle!\n";
            return;        // abort: distances are not well-defined
        }
    }

    // [54] Print final distances
    cout << "Shortest distances from source " << src << ":\n"; 
    for (int i = 0; i < n; i++) {                 
        cout << "To " << i << " = ";               
        if (dist[i] == INF) cout << "INF\n";       // unreachable
        else   cout << dist[i] << "\n"; 
    }
}

// [60] ---- Demo main(): build graph, run Bellman–Ford, print a path ----
int main() {                                      
    int n = 5;              // vertices 0..4 (adjust as needed)

    // [63] Sample directed edges (can include negatives; avoid negative cycles)
    addEdge(0, 1,  6);                           
    addEdge(0, 2,  7);                         
    addEdge(1, 2,  8);                         
    addEdge(1, 3,  5);                         
    addEdge(1, 4, -4);                         
    addEdge(2, 3, -3);                          
    addEdge(2, 4,  9);                           
    addEdge(3, 1, -2);                           
    addEdge(4, 3,  7);                         
    addEdge(4, 0,  2);                          

    int src  = 0;               //  choose source
    bellmanFord(n, src);       //  compute shortest paths (and detect cycles)

    int dest = 4;         // show one path example: src -> dest
    cout << "\nPath from " << src << " to " << dest << ": "; 
    printPath(dest);         //  reconstruct via parent[]
    cout << "\n";                               
    return 0;                                     
}
