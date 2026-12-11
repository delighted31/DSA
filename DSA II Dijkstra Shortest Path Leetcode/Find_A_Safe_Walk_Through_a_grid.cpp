/*You are given an m x n binary matrix grid and an integer health.

You start on the upper-left corner (0, 0) and would like to get to the lower-right corner (m - 1, n - 1).

You can move up, down, left, or right from one cell to another adjacent cell as long as your health remains positive.

Cells (i, j) with grid[i][j] = 1 are considered unsafe and reduce your health by 1.

Return true if you can reach the final cell with a health value of 1 or more, and false otherwise.*/


// [01] --- Problem: "Find a Safe Walk Through a Grid" -------------------------
//      Move 4-directionally from (0,0) to (m-1,n-1).
//      Entering a cell with value 1 reduces health by 1 (cost = 1). Cell 0 costs 0.
//      You must ARRIVE with health >= 1, so total cost must be < health.
//      This is a shortest-path with non-negative costs -> Dijkstra fits.
//      We implement Dijkstra using ONLY plain arrays (no vector), with int types.


#include <iostream>     
#include <climits>       
using namespace std;     

// [07] --- Limits & constants --------------------------------------------------
const int MAXR = 105;    // [08] maximum rows supported (tweak if needed)
const int MAXC = 105;    // [09] maximum cols supported (tweak if needed)
const int INF  = INT_MAX;// [10] a very large number to represent "unknown/very far"

// [11] --- Global storage (plain C-style arrays) -------------------------------
//      We'll store distances and visited flags for each cell.
int  gridArr[MAXR][MAXC];    // [12] input grid: 0 or 1
int  distArr[MAXR][MAXC];    // [13] distArr[r][c] = minimal cost found so far to reach (r,c)
bool visArr[MAXR][MAXC];     // [14] visArr[r][c] = true if Dijkstra has finalized (r,c)

// [15] --- Utility: check inside grid bounds ----------------------------------
bool inBounds(int r, int c, int R, int C) { 
    return (r >= 0 && r < R && c >= 0 && c < C); 
}

// [18] --- Pick the unvisited cell with minimum dist (O(R*C)) ------------------
//      This replaces a priority_queue so we avoid vectors/containers.
void pickMinUnvisited(int R, int C, int &outR, int &outC) { 
    int best = INF;             // [20] best distance seen so far
    outR = -1;                  // [21] will hold row of best cell
    outC = -1;                  // [22] will hold col of best cell
    for (int r = 0; r < R; r++) {           // [23] scan all rows
        for (int c = 0; c < C; c++) {       // [24] scan all cols
            if (!visArr[r][c] && distArr[r][c] < best) { // [25] candidate?
                best = distArr[r][c];       // [26] remember best distance
                outR = r;                   // [27] remember coordinates
                outC = c;                  
            }
        }
    }
}

// [29] --- Dijkstra on a 2D grid (cost to ENTER a cell is grid[r][c]) ----------
bool canReachSafely(int R, int C, int health) {    
    // [31] Initialize dist and visited arrays
    for (int r = 0; r < R; r++) {                   
        for (int c = 0; c < C; c++) {              
            distArr[r][c] = INF;                    // [34] unknown distance
            visArr[r][c]  = false;                  // [35] not finalized yet
        }
    }

    distArr[0][0] = gridArr[0][0]; // [36] cost includes starting cell (entering start)

    // [37] Dijkstra main loop: at most R*C iterations to finalize all cells
    for (int iter = 0; iter < R * C; iter++) {      
        int ur, uc;                                 // [39] u = current cell
        pickMinUnvisited(R, C, ur, uc);             // [40] choose closest unvisited cell
        if (ur == -1) break;                        // [41] nothing reachable remains
        visArr[ur][uc] = true;                      // [42] finalize u

        // [43] Early stop: if target is finalized we can decide immediately
        if (ur == R - 1 && uc == C - 1) break;      

        // [45] Try relaxing 4 neighbors (up, down, left, right)
        //      Offsets for 4 directions in two small fixed arrays:
        int dr[4] = {-1, 1, 0, 0};                  // [46] row deltas
        int dc[4] = { 0, 0,-1, 1};                  // [47] col deltas
        for (int k = 0; k < 4; k++) {               // [48] check each neighbor
            int vr = ur + dr[k];                    // [49] neighbor row
            int vc = uc + dc[k];                    // [50] neighbor col
            if (!inBounds(vr, vc, R, C)) continue;  // [51] skip out-of-grid

            if (visArr[vr][vc]) continue;           // [52] skip already finalized

            if (distArr[ur][uc] == INF) continue;   // [53] defensive: unreachable u

            int w = gridArr[vr][vc];                // [54] cost to ENTER neighbor (0 or 1)
            int cand = distArr[ur][uc] + w;         // [55] total cost if we go via u
            if (cand < distArr[vr][vc]) {           // [56] is this better?
                distArr[vr][vc] = cand;             // [57] record new best cost
            }
        }
    }

    int need = distArr[R - 1][C - 1];               // [58] minimal # of 1-cells stepped on
    if (need == INF) return false;                  // [59] target unreachable at all
    return (need < health);                         // [60] must arrive with health >= 1
}

// [61] --- Main: read input, run, print "true"/"false" -------------------------
// [02] --- Sample input to paste in console -----------------------------------
// 3 4
// 0 1 0 0
// 1 0 1 0
// 0 0 0 1
// 3
// Meaning: m=3, n=4, then the 3x4 grid, then health=3.
int main() {                                        
    int m, n;                                       // [63] grid dimensions
    if (!(cin >> m >> n)) return 0;                 // [64] read rows and cols

    for (int i = 0; i < m; i++) {                   // [65] read the grid values
        for (int j = 0; j < n; j++) {              
            cin >> gridArr[i][j];                   // [67] either 0 or 1
        }
    }

    int health;                                     // [68] starting health
    cin >> health;                                  

    bool ok = canReachSafely(m, n, health);         // [70] run Dijkstra on grid
    cout << (ok ? "true" : "false") << "\n";        // [71] print as required
    return 0;                                       
}
