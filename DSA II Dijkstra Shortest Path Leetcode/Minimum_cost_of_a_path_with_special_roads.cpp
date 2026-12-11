/*You are given an array start where start = [startX, startY] represents your initial position (startX, startY)
 in a 2D space. You are also given the array target where target = [targetX, targetY] represents your
  target position (targetX, targetY).

The cost of going from a position (x1, y1) to any other position in the space (x2, y2) is |x2 - x1| + |y2 - y1|.

There are also some special roads. You are given a 2D array specialRoads where 
specialRoads[i] = [x1i, y1i, x2i, y2i, costi] indicates that the ith special road goes in one direction 
from (x1i, y1i) to (x2i, y2i) with a cost equal to costi. You can use each special road any number of times.

Return the minimum cost required to go from (startX, startY) to (targetX, targetY).*/



#include <iostream>        
#include <climits>           
using namespace std;          

// [05] -------------------- Problem-specific limits ----------------
const int MAXR = 205;        // [06] max special roads
const int MAXN = 2*MAXR + 2; // [07] nodes = start,target + endpoints of roads

// [08] -------------------- Types & constants ----------------------
const int INF = 1000000000;  // [09] a big "infinity" that won't overflow in sums here

// [10] -------------------- Storage for nodes & graph --------------
int X[MAXN];                 // [11] X[i] = x-coordinate of node i
int Y[MAXN];                 // [12] Y[i] = y-coordinate of node i
int W[MAXN][MAXN];           // [13] W[i][j] = edge cost from i to j (Manhattan or special)

// [14] -------------------- Utility: absolute value for int --------
inline int myabs(int a) {    // [15] compute |a|
    return (a >= 0) ? a : -a;
}

// [17] -------------------- Manhattan distance ---------------------
inline int manhattan(int i, int j) {               
    return myabs(X[i] - X[j]) + myabs(Y[i] - Y[j]); 
}

// [20] -------------------- Dijkstra (array, O(N^2)) ---------------
int dijkstra(int n, int src, int dst) { // [21] n nodes, from src to dst
    int dist[MAXN];                     // [22] best known distance from src
    bool used[MAXN];                    // [23] whether node has been finalized

    for (int i = 0; i < n; ++i) {       // [24] init arrays
        dist[i] = INF;                  
        used[i] = false;               
    }
    dist[src] = 0;                      // [27] distance to source is 0

    for (int iter = 0; iter < n; ++iter) { // [28] up to n selections
        int u = -1;                         // [29] closest unfinalized node
        int best = INF;                     // [30] its distance
        for (int i = 0; i < n; ++i) {       // [31] pick next node
            if (!used[i] && dist[i] < best) { 
                best = dist[i];           
                u = i;                     
            }
        }
        if (u == -1) break;                 // [35] nothing reachable
        used[u] = true;                     // [36] finalize u

        for (int v = 0; v < n; ++v) {       // [37] relax edges u -> v
            if (W[u][v] >= INF) continue;   // [38] no edge
            // [39] guard overflow not needed with our INF choice in typical tests
            if (dist[u] + W[u][v] < dist[v])// [40] better path?
                dist[v] = dist[u] + W[u][v];// [41] update
        }
    }
    return dist[dst];                       // [42] answer
}

// [43] -------------------- Main: read, build, solve ----------------
int main() {                               
    // Input:
    // startX startY
    // targetX targetY
    // R
    // R lines: x1 y1 x2 y2 cost
    int sx, sy;         //start coordinates                   
    int tx, ty;         //target coordinates                  
    int R;              //no of special roads                    
    cin >> sx >> sy;                      
    cin >> tx >> ty;                     
    cin >> R;                             

    int n = 0;                    // [51] node count
    X[n] = sx; Y[n] = sy; ++n;     // [52] node 0: start
    X[n] = tx; Y[n] = ty; ++n;       // [53] node 1: target

    int roadStartIdx[MAXR];      // [54] index of each road's start node
    int roadEndIdx[MAXR];         // [55] index of each road's end node
    int roadCost[MAXR];          // [56] special cost

    for (int i = 0; i < R; ++i) {    // [57] read roads
        int x1, y1, x2, y2, c;     //temp holders for one road     
        cin >> x1 >> y1 >> x2 >> y2 >> c;  //read a road
        X[n] = x1; Y[n] = y1;         //assign node for (x1,y1)
        roadStartIdx[i] = n;     //remember its index          
        ++n;                              
        X[n] = x2; Y[n] = y2;    //assign node for (x2,y2)          
        roadEndIdx[i] = n;      //remembr its index            
        ++n;                               
        roadCost[i] = c;       //store the road's cost             
    }
//----Initialize full graph with Manhattan edges------
    for (int i = 0; i < n; ++i) {      // [67] init full graph with walking edges
        for (int j = 0; j < n; ++j) {      
            if (i == j) W[i][j] = 0;      
            else        W[i][j] = manhattan(i, j); //defalut edge cost: walk directly
        }
    }
//---Overlay directed special roads (use cheaper of two options)---
    for (int i = 0; i < R; ++i) {     // [71] overlay directed special edges
        int a = roadStartIdx[i];    //start node index of this road       
        int b = roadEndIdx[i];      //end node index of this road        
        int walk = manhattan(a, b);   //walking cost between endpoints      
        int c = roadCost[i];        //stated special road cost       
        if (c < W[a][b]) W[a][b] = c;     // [76] apply cheaper special cost
        if (walk < W[a][b]) W[a][b] = walk; // [77] never worse than walking
    }

    int ans = dijkstra(n, 0, 1);       // [78] compute minimal cost solve from node 0 to node 1
    cout << ans << "\n";         // [79] output answer
    return 0;                               
}
