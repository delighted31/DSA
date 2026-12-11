/*There is a dungeon with n x m rooms arranged as a grid.

You are given a 2D array moveTime of size n x m, where moveTime[i][j] represents
 the minimum time in seconds after which the room opens and can be moved to.
  You start from the room (0, 0) at time t = 0 and can move to an adjacent room.
   Moving between adjacent rooms takes exactly one second.

Return the minimum time to reach the room (n - 1, m - 1).

Two rooms are adjacent if they share a common wall, either horizontally or vertically.*/


#include <iostream>   
#include <climits>    
using namespace std;  

// [05] ---------------- Problem limits (fixed arrays; no vector) ---------------
const int MAXR = 300;          // [06] max rows we will allow
const int MAXC = 300;          // [07] max cols we will allow
const int MAXV = MAXR * MAXC;  // [08] max number of cells (nodes) in grid
const int INF  = INT_MAX ;  // [09] safe "infinity" to avoid addition overflow

// [10] ---------------- Grid storage ------------------------------------------
int nRows, nCols;                      // [11] actual rows, cols read from input
int openTime[MAXR][MAXC];              // [12] moveTime[i][j] (when cell becomes enterable)

// [13] ---------------- Dijkstra state (arrays) -------------------------------
// dist[u] = earliest time we can stand in node u (flattened index)
int distArr[MAXV];                     // [14] best known arrival times
bool done[MAXV];                       // [15] whether node u is finalized

// [16] --------- Binary min-heap implemented with plain arrays ----------------
int heapT[MAXV + 5];                   // [17] heap times (keys)
int heapU[MAXV + 5];                   // [18] heap nodes (values)
int heapSz = 0;                        // [19] current heap size

// [20] swap two heap positions (utility)
void heapSwap(int i, int j) {      
    int t = heapT[i]; heapT[i] = heapT[j]; heapT[j] = t;      
    int u = heapU[i]; heapU[i] = heapU[j]; heapU[j] = u;     
}

// [24] push a pair (time t, node u) into min-heap
void heapPush(int t, int u) {       
    ++heapSz;                          // [26] new element at the end
    heapT[heapSz] = t;                
    heapU[heapSz] = u;             
    int i = heapSz;                
    // [30] sift up while parent has larger key
    while (i > 1) {                
        int p = i / 2;                 // [32] parent index
        if (heapT[p] <= heapT[i])      // [33] heap property satisfied?
            break;                 
        heapSwap(p, i);                // [35] else swap with parent
        i = p;                         // [36] and continue
    }
}

// [37] pop the minimum; returns false if heap empty
bool heapPop(int &t, int &u) {       
    if (heapSz == 0) return false;   
    t = heapT[1];                      // [40] root key
    u = heapU[1];                      // [41] root value
    heapT[1] = heapT[heapSz];          // [42] move last element to root
    heapU[1] = heapU[heapSz];        
    --heapSz;                          // [44] shrink heap
    int i = 1;                         
    // [46] sift down to restore heap property
    while (true) {                   
        int l = i * 2, r = l + 1;      // [48] children
        if (l > heapSz) break;         // [49] no children → stop
        int m = l;                     // [50] pick smaller child
        if (r <= heapSz && heapT[r] < heapT[l]) m = r; // [51]
        if (heapT[i] <= heapT[m]) break;               // [52] already OK
        heapSwap(i, m);                // [53] swap with smaller child
        i = m;                         // [54] continue down
    }
    return true;                 
}

// [56] ----------- Helpers to convert (r,c) <-> node index --------------------
 int id(int r, int c) {          // [57] flatten (r,c) into single index
    return r * nCols + c;            
}

// [59] ---------------- Core relaxation rule for this problem ------------------
// From cell u at time t, to neighbor v (r2,c2) which opens at openTime[r2][c2]:
// We must wait until max(t, open[v]) BEFORE starting the step; moving costs 1 sec.
// So arrival = max(t, open[v]) + 1.
 int arriveTime(int currT, int r2, int c2) { 
    int waitStart = (currT > openTime[r2][c2]) ? currT : openTime[r2][c2]; 
    if (waitStart >= INF - 2) return INF;                                  
    return waitStart + 1;                                                
}

// [64] ---------------- Dijkstra over the grid --------------------------------
int solve() {                          // [65] returns earliest time to reach (n-1,m-1)
    int V = nRows * nCols;             // [66] total nodes
    for (int i = 0; i < V; ++i) {      // [67] init distances and done flags
        distArr[i] = INF;            
        done[i] = false;         
    }
    heapSz = 0;                        // [70] clear heap

    distArr[0] = 0;                    // [71] start at (0,0) at time 0 (already inside)
    heapPush(0, 0);                    // [72] push source into heap

    // [73] 4-neighborhood deltas
    const int dr[4] = {1, -1, 0, 0};   
    const int dc[4] = {0, 0, 1, -1};   

    while (heapSz) {                   // [76] standard Dijkstra loop
        int t, u;                      // [77] will hold current best (time, node)
        heapPop(t, u);                 // [78] extract node with minimum time
        if (done[u]) continue;         // [79] skip if already finalized
        done[u] = true;                // [80] finalize u

        if (u == id(nRows - 1, nCols - 1)) // [81] early exit if target finalized
            return t;              

        int r = u / nCols;             // [83] recover row from id
        int c = u % nCols;             // [84] recover col from id

        for (int k = 0; k < 4; ++k) {  // [85] explore 4 neighbors
            int nr = r + dr[k];        // [86] neighbor row
            int nc = c + dc[k];        // [87] neighbor col
            if (nr < 0 || nr >= nRows || nc < 0 || nc >= nCols) continue; // [88] bounds

            int v = id(nr, nc);        // [89] neighbor node id
            if (done[v]) continue;     // [90] no need if already finalized

            int nt = arriveTime(t, nr, nc); // [91] compute earliest arrival to neighbor
            if (nt < distArr[v]) {     // [92] relaxation: found better time?
                distArr[v] = nt;       // [93] update best known time
                heapPush(nt, v);       // [94] push into heap for processing
            }
        }
    }
    return distArr[id(nRows - 1, nCols - 1)]; // [95] in case no early exit
}

// [96] ---------------------- Main: read, solve, print -------------------------
int main() {                        
    // [98] -------- Input format (sample shown below) ----------
    // First line: nRows nCols
    // Next nRows lines: nCols integers for moveTime matrix
    //
    // Sample Input:
    // 2 2
    // 0 4
    // 4 4
    //
    // Expected Output: 6

    cout << "Enter n m, then the grid:\n"; // [99] small prompt for console use
    if (!(cin >> nRows >> nCols)) return 0; // [100] read dimensions or exit

    for (int i = 0; i < nRows; ++i) {       // [101] read matrix values
        for (int j = 0; j < nCols; ++j) {  
            cin >> openTime[i][j];         
        }
    }

    int ans = solve();                      // [104] run Dijkstra on the grid
    cout << ans << "\n";                    // [105] print earliest time to (n-1,m-1)
    return 0;                             
}
