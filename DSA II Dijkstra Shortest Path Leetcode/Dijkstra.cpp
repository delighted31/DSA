#include <iostream>     
#include <climits>      
using namespace std;   

// [05] --- Constants ---
const int MAX = 100;    //  maximum number of vertices supported
const int INF = INT_MAX;  //  a very large number to represent "no connection"

// [08] --- Global structures (adjacency matrix + parent array) ---
int graph[MAX][MAX];    //  graph[i][j] holds weight of edge i->j (or INF if none)
int parent[MAX];        //  parent[v] stores previous node on the shortest path to v

// [11] --- Initialize graph to a clean state ---
//        Diagonal = 0 (distance to itself); others = INF (no edge yet)
void initGraph(int n) {                           
    for (int i = 0; i < n; i++) {                 
        for (int j = 0; j < n; j++) {             
            graph[i][j] = (i == j) ? 0 : INF;     //  0 on diagonal, INF otherwise
        }
    }
}

// [16] --- Add an undirected weighted edge (u <-> v) with weight w ---
void addEdge(int u, int v, int w) {               
    graph[u][v] = w;       //  edge u->v
    graph[v][u] = w;       //  edge v->u (undirected)
}

// [20] --- Utility: find the unvisited vertex with the smallest dist[] value ---
int minDistance(int dist[], bool visited[], int n) {  
    int minVal = INF;        //  best-so-far distance
    int minIndex = -1;        //  index of vertex with min distance
    for (int v = 0; v < n; v++) {       //  scan all vertices
        if (!visited[v] && dist[v] < minVal) {   //  pick smallest among unvisited
            minVal = dist[v];                     
            minIndex = v;                          
        }
    }
    return minIndex;                              
}

// [29] --- Dijkstra’s algorithm (single-source shortest paths) ---
//        Preconditions: all edge weights must be NON-NEGATIVE.
void dijkstra(int src, int n) {                    
    int  dist[MAX];         //  dist[v] = current best distance from src to v
    bool visited[MAX];      //  visited[v] = true after we "finalize" v

    // [33] Initialize distances, visited flags, and parents
    for (int i = 0; i < n; i++) {                 
        dist[i] = INF;       //  unknown distances start at INF
        visited[i] = false;    //  nothing finalized at start
        parent[i] = -1;           //  -1 means "no parent yet"
    }
    dist[src] = 0;     //  distance from src to itself is 0

    // [39] Main loop: we do at most n-1 relaxations
    for (int count = 0; count < n - 1; count++) {  
        int u = minDistance(dist, visited, n);     //  pick closest unvisited vertex

        if (u == -1) break;     //  no reachable unvisited vertices remain
        visited[u] = true;      //  finalize u

        // [44] Try to relax all neighbors v of u
        for (int v = 0; v < n; v++) {             
            // [46] Relaxation conditions:
            //      1) v not finalized,
            //      2) edge u->v exists,
            //      3) going through u improves dist[v]
            if (!visited[v] && graph[u][v] != INF &&
                dist[u] != INF &&        //  avoid overflow if dist[u] is INF
                dist[u] + graph[u][v] < dist[v])  //  found a shorter path to v?
            {
                dist[v] = dist[u] + graph[u][v];  //  update best distance
                parent[v] = u;                    //  remember path: v comes from u
            }
        }
    }

    // [51] Report shortest distances from src
    cout << "Shortest distances from source " << src << ":\n"; 
    for (int i = 0; i < n; i++) {               
        if (dist[i] == INF)                      
            cout << "To " << i << " = INF\n";    // not reachable
        else
            cout << "To " << i << " = " << dist[i] << "\n"; 
    }
}

// [57] --- Print the path from src to dest using the 'parent' chain ---
//        This is a recursive reconstruction (src prints first, dest last).
void printPath(int dest) {                         
    if (parent[dest] == -1) {     //  base: this is the source or unreachable
        cout << dest << " ";     //  print node
        return;                                   
    }
    printPath(parent[dest]);   // print path up to parent first
    cout << dest << " ";        // then this node (gives src ... dest order)
}

// [64] --- Demo main() to build a small graph and run Dijkstra ---
int main() {                                     
    int n = 5;       // number of vertices: 0..4
    initGraph(n);     // set up adjacency matrix with 0/INF

    // [68] Undirected weighted edges (example graph)
    addEdge(0, 1, 10);                             
    addEdge(0, 4, 5);                              
    addEdge(1, 2, 1);                              
    addEdge(1, 4, 2);                              
    addEdge(2, 3, 4);                             
    addEdge(3, 0, 7);                             
    addEdge(3, 2, 6);                              
    addEdge(4, 2, 9);                              
    addEdge(4, 3, 2);                              

    int src = 0;        // choose source vertex
    dijkstra(src, n);      // compute shortest paths from src

    int dest = 3;        // choose a destination to show path
    cout << "\nPath from " << src << " to " << dest << ": "; 
    printPath(dest);     //  prints the actual route using parents
    cout << "\n";                                 

    cout << "Note: Cost equals the distance printed above for node " << dest << ".\n"; 
    return 0;                                      
}
