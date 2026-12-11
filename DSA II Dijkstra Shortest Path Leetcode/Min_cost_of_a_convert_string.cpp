/*You are given two 0-indexed strings source and target, both of length n and consisting of lowercase
 English letters. You are also given two 0-indexed character arrays original and changed, and an integer
  array cost, where cost[i] represents the cost of changing the character original[i] to the character changed[i].

You start with the string source. In one operation, you can pick a character x from the string and change 
it to the character y at a cost of z if there exists any index j such that cost[j] == z, original[j] == x,
 and changed[j] == y.

Return the minimum cost to convert the string source to the string target using any number of operations. 
If it is impossible to convert source to target, return -1.

Note that there may exist indices i, j such that original[j] == original[i] and changed[j] == changed[i].*/


#include <iostream>      
#include <climits>      
using namespace std;     

// [05] --- Graph constants (alphabet) ---
const int ALPHA = 26;          // [06] nodes are 'a'..'z' mapped to 0..25
const int INF   = 1000000000;  // [07] a large "infinity" that won't overflow on sums

// [08] --- Storage: adjacency matrix & APSP distances (no vectors) ---
int costMat[ALPHA][ALPHA];     // [09] costMat[u][v] = edge cost u->v (or INF if none)
int distAll[ALPHA][ALPHA];     // [10] distAll[s][t] = min cost from s to t after Dijkstra(s)

// [11] --- Initialize the 26x26 graph: 0 on diagonal, INF elsewhere ---
void initGraph() {                           
    for (int i = 0; i < ALPHA; i++) {        
        for (int j = 0; j < ALPHA; j++) {    
            costMat[i][j] = (i == j) ? 0 : INF;  // [15] self cost 0; no edge yet => INF
        }
    }
}

// [16] --- Add/relax a directed edge u->v with cost w (keep minimum) ---
void addRule(char fromC, char toC, int w) {  
    int u = fromC - 'a';                       // [18] map 'a'..'z' to 0..25
    int v = toC   - 'a';                      
    if (w < costMat[u][v]) costMat[u][v] = w;  // [20] keep best direct edge seen
}

// [21] --- Utility: pick unvisited vertex with smallest dist[] ---
int pickMin(int dist[], bool used[]) {         
    int bestIdx = -1;                          // [23] index of current best
    int bestVal = INF;                         // [24] value of current best
    for (int v = 0; v < ALPHA; v++) {          
        if (!used[v] && dist[v] < bestVal) {   
            bestVal = dist[v];                
            bestIdx = v;                      
        }
    }
    return bestIdx;                          
}

// [30] --- Single-source Dijkstra on 26-node graph (non-negative edges) ---
void dijkstraFrom(int src, int outDist[]) {    
     int  dist[ALPHA];                   // [32] local distance array
     bool used[ALPHA];                   // [33] visited/finalized flags

    for (int i = 0; i < ALPHA; i++) {          // [34] reset state
        dist[i] = INF;                      
        used[i] = false;                    
    }
    dist[src] = 0;                      // [37] source to itself is 0

    // [38] repeat up to ALPHA times (tiny graph)
    for (int it = 0; it < ALPHA; it++) {       
        int u = pickMin(dist, used);           // [40] closest unvisited node
        if (u == -1) break;                    // [41] nothing reachable left
        used[u] = true;                        // [42] finalize u

        // [43] relax all neighbors v of u (scan adjacency row)
        for (int v = 0; v < ALPHA; v++) {    
            if (costMat[u][v] == INF) continue;    // [45] no edge u->v, skip
            if (dist[u] + costMat[u][v] < dist[v]) { // [46] shorter path found?
                dist[v] = dist[u] + costMat[u][v];   // [47] update best distance
            }
        }
    }

    // [48] copy result to caller's buffer
    for (int v = 0; v < ALPHA; v++) outDist[v] = dist[v]; 
}

// [50] --- Precompute all-pairs min costs using 26 Dijkstra runs ---
void buildAllPairs() {                        
    for (int s = 0; s < ALPHA; s++) {        
        dijkstraFrom(s, distAll[s]);            // [53] fill distAll[s][*]
    }
}

// [54] --- Main: read input, compute answer, print result ---
/*source
target
m
m lines: <orig_char> <new_char> <cost>
*/
int main() {                                    
    
    string source, target;                      // [58] the two strings
    if (!(cin >> source)) return 0;             // [59] read source
    cin >> target;                              // [60] read target

    int m;                                      // [61] number of rules
    cin >> m;                                

    initGraph();                              // [63] start with 0/INF matrix

    // [64] read m conversion rules: x y w
    for (int i = 0; i < m; i++) {              
        char x, y; int w;                       
        cin >> x >> y >> w;                    
        addRule(x, y, w);                       // [68] keep smallest direct cost
    }

    // [69] build all-pairs shortest costs via Dijkstra (26 runs)
    buildAllPairs();                          

    // [71] validate length equality (LeetCode guarantees it, but be safe)
   // if (source.size() != target.size()) {     
    //    cout << -1 << "\n";                     
   //     return 0;                               
  //  }

    // [75] accumulate answer position-by-position
    int Total = 0;                         // [76] sum can fit in int*|S|, but safer in long
    //int n=target.size();
    for (int i = 0; i < source.size(); i++) { 
        char a = source[i];                     
        char b = target[i];                     
        if (a == b) continue;                   // [80] same letter => cost 0
        int u = a - 'a';                       
        int v = b - 'a';                       
        int c = distAll[u][v];                  // [83] precomputed min cost u->v
        if (c >= INF) {                         // [84] unreachable => impossible
            cout << -1 << "\n";                
            return 0;                        
        }
        Total += c;                         // [87] add to total
    }

    cout << Total << "\n";                  // [88] print minimum total cost
    return 0;                                   
}
