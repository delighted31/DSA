/*There are n cities numbered from 0 to n-1. Given the array edges where edges[i] = [fromi, toi, weighti] represents
 a bidirectional and weighted edge between cities fromi and toi, and given the integer distanceThreshold.

Return the city with the smallest number of cities that are reachable through some path and whose distance is at
 most distanceThreshold, If there are multiple such cities, return the city with the greatest number.

Notice that the distance of a path connecting cities i and j is equal to the sum of the edges' weights along 
that path.*/


#include <iostream>    
#include <climits>      
using namespace std;    
const int MAX = 105;    
const int INF = 1000000000;   
int graph[MAX][MAX];       

//Scratch arrays reused by Dijkstra 
int distArr[MAX];  //current best distances from a source
bool used[MAX];   //whether a node is "finalized"

//Initialize matrix: 0 on diagonal, INF elsewhere
void initGraph(int n) {                    
    for (int i = 0; i < n; ++i) {           
        for (int j = 0; j < n; ++j) {      
            graph[i][j] = (i == j) ? 0 : INF; 
        }
    }
}

//Add an undirected edge (keep the smallest if duplicates appear) 
void addEdge(int u, int v, int w) {        
    if (w < graph[u][v]) {   //only keep the lightest parallel edge
        graph[u][v] = w;                 
        graph[v][u] = w;                
    }
}

//Helper: choose the un-used vertex with minimum dist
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

//Run Dijkstra from 'src' on our matrix; return count of reachable
//cities with distance <= threshold (excluding the source itself).
int dijkstraCount(int src, int n, int threshold) { 
    //reset working arrays
    for (int i = 0; i < n; ++i) {          
        distArr[i] = INF;                  
        used[i] = false;                  
    }
    distArr[src] = 0;  //distance to itself is 0

    //Dijkstra with adjacency matrix 
    for (int step = 0; step < n; ++step) {  //at most n extractions
        int u = pickMin(n);   //closest unfinalized node
        if (u == -1) break;    //remaining nodes are unreachable
        used[u] = true;     //finalize u

        //relax every neighbor 'v'
        for (int v = 0; v < n; ++v) {       
            if (!used[v] && graph[u][v] != INF) {        //edge exists
                if (distArr[u] + graph[u][v] < distArr[v]) { //shorter path?
                    distArr[v] = distArr[u] + graph[u][v];   //update
                }
            }
        }
    }

    //count cities within threshold (except the source)
    int cnt = 0;                          
    for (int i = 0; i < n; ++i) {        
        if (i == src) continue;     //don't count self
        if (distArr[i] <= threshold) cnt++; 
    }
    return cnt;                             
}

//Pick city with the smallest count; break ties by largest index.
int main() {                               

    int n, m;   
    if (!(cin >> n >> m))
     return 0;          

    initGraph(n);                         
    //read m undirected weighted edges
    for (int i = 0; i < m; ++i) {         
        int u, v, w;                       
        cin >> u >> v >> w;               
        addEdge(u, v, w);                  
    }

    int threshold;                         
    cin >> threshold;                     

    int bestCity = -1;    //answer city
    int bestCount = INT_MAX;   //we want the minimum count

    //run Dijkstra from every city and apply tie-breaking rule
    for (int s = 0; s < n; ++s) {         
        int c = dijkstraCount(s, n, threshold); 
        //if c is smaller, or equal but s is larger index, update
        if (c < bestCount || (c == bestCount && s > bestCity)) { 
            bestCount = c;                   
            bestCity  = s;                   
        }
    }
    cout << bestCity << "\n";   
    return 0;                              
}
