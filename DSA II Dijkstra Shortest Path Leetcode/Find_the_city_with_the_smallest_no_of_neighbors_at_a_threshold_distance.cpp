/*There are n cities numbered from 0 to n-1. Given the array edges where edges[i] = [fromi, toi, weighti] represents
 a bidirectional and weighted edge between cities fromi and toi, and given the integer distanceThreshold.

Return the city with the smallest number of cities that are reachable through some path and whose distance is at
 most distanceThreshold, If there are multiple such cities, return the city with the greatest number.

Notice that the distance of a path connecting cities i and j is equal to the sum of the edges' weights along 
that path.*/


#include <iostream>    
#include <climits>      
using namespace std;    

// [05] --- Limits & "infinity" ---
const int MAX = 105;          // [06] supports up to 100 cities comfortably
const int INF = 1000000000;   // [07] big number to mean "no path" (1e9)

// [08] --- Graph storage: adjacency matrix ---
//        graph[i][j] = weight of edge i<->j, or INF if no edge. Diagonal = 0.
int graph[MAX][MAX];       

// [10] --- Scratch arrays reused by Dijkstra ---
int distArr[MAX];        // [11] current best distances from a source
bool used[MAX];          // [12] whether a node is "finalized"

// [13] --- Initialize matrix: 0 on diagonal, INF elsewhere ---
void initGraph(int n) {                    
    for (int i = 0; i < n; ++i) {           
        for (int j = 0; j < n; ++j) {      
            graph[i][j] = (i == j) ? 0 : INF; 
        }
    }
}

// [18] --- Add an undirected edge (keep the smallest if duplicates appear) ---
void addEdge(int u, int v, int w) {        
    if (w < graph[u][v]) {        // [20] only keep the lightest parallel edge
        graph[u][v] = w;                 
        graph[v][u] = w;                
    }
}

// [23] --- Helper: choose the un-used vertex with minimum dist ---
int pickMin(int n) {                     
    int idx = -1;                       
    int best = INF;                      
    for (int i = 0; i < n; ++i) {        
        if (!used[i] && distArr[i] < best) {
            best = distArr[i];            
            idx = i;                      
        }
    }
    return idx;                          
}

// [32] --- Run Dijkstra from 'src' on our matrix; return count of reachable
//        cities with distance <= threshold (excluding the source itself).
int dijkstraCount(int src, int n, int threshold) { 
    // [34] reset working arrays
    for (int i = 0; i < n; ++i) {          
        distArr[i] = INF;                  
        used[i] = false;                  
    }
    distArr[src] = 0;         // [38] distance to itself is 0

    // [39] classic O(n^2) Dijkstra with adjacency matrix (no heap, no vector)
    for (int step = 0; step < n; ++step) {  // [40] at most n extractions
        int u = pickMin(n);                 // [41] closest unfinalized node
        if (u == -1) break;                 // [42] remaining nodes are unreachable
        used[u] = true;                     // [43] finalize u

        // [44] relax every neighbor 'v'
        for (int v = 0; v < n; ++v) {       
            if (!used[v] && graph[u][v] != INF) {            // [46] edge exists
                if (distArr[u] + graph[u][v] < distArr[v]) { // [47] shorter path?
                    distArr[v] = distArr[u] + graph[u][v];   // [48] update
                }
            }
        }
    }

    // [49] count cities within threshold (except the source)
    int cnt = 0;                          
    for (int i = 0; i < n; ++i) {        
        if (i == src) continue;             // [52] don't count self
        if (distArr[i] <= threshold) cnt++; 
    }
    return cnt;                             
}

// [55] --- Main logic for LeetCode 1334’s requirement ---
//        Pick city with the SMALLEST count; break ties by LARGEST index.
int main() {                               

    int n, m;                                // [59] n=cities 0..n-1, m=edges
    if (!(cin >> n >> m)) return 0;          

    initGraph(n);                         

    // [62] read m undirected weighted edges
    for (int i = 0; i < m; ++i) {         
        int u, v, w;                       
        cin >> u >> v >> w;               
        addEdge(u, v, w);                  
    }

    int threshold;                         
    cin >> threshold;                     

    int bestCity = -1;                // [69] answer city
    int bestCount = INT_MAX;         // [70] we want the minimum count

    // [71] run Dijkstra from every city and apply tie-breaking rule
    for (int s = 0; s < n; ++s) {         
        int c = dijkstraCount(s, n, threshold); 
        // [74] if c is smaller, or equal but s is larger index, update
        if (c < bestCount || (c == bestCount && s > bestCity)) { 
            bestCount = c;                   
            bestCity  = s;                   
        }
    }

    // [78] Print just the required answer (and optional info line)
    cout << bestCity << "\n";            // [79] city with smallest #neighbors (tie -> largest index)
    // If you also want to see that minimum count, uncomment:
    // cout << "Reachable count within threshold = " << bestCount << "\n"; 

    return 0;                              
}
