/*There is a dungeon with n x m rooms arranged as a grid.

You are given a 2D array moveTime of size n x m, where moveTime[i][j] represents the
 minimum time in seconds when you can start moving to that room. You start from
  the room (0, 0) at time t = 0 and can move to an adjacent room. Moving between 
  adjacent rooms takes one second for one move and two seconds for the next, 
  alternating between the two.

Return the minimum time to reach the room (n - 1, m - 1).

Two rooms are adjacent if they share a common wall, either horizontally or vertically.*/


#include <iostream>                 
#include <climits>                   
using namespace std;                

// -------- fixed sizes / sentinels ----------
const int MAXN = 105;               // max grid side (so arrays are static)
const int INF  = INT_MAX;           // "infinite" time

// -------- global storage (no vectors) -------
int n, m;                           // grid size
int moveTime[MAXN][MAXN];           // earliest time you may START moving into cell
int distArr[MAXN * MAXN * 2];       // Dijkstra distance on expanded states
bool used[MAXN * MAXN * 2];         // finalized flags

// map (row i, col j, parity p) -> linear node id
inline int ID(int i, int j, int p) { return (i * m + j) * 2 + p; } // p=0 next step costs 1, p=1 next costs 2
// 4-neighbour deltas
const int di[4] = {-1, 0, 1, 0};    // row offsets: up, left, down, right
const int dj[4] = { 0,-1, 0, 1};    // col offsets

// ---------------- Dijkstra on (i,j,parity) graph ----------------
int dijkstra_grid() {
    int totalStates = n * m * 2;                       // total nodes in expanded graph
    for (int s = 0; s < totalStates; ++s) {         // init all nodes
        distArr[s] = INF;                            // not reached yet
        used[s]    = false;                             // not finalized
    }
    int start = ID(0, 0, 0);                          // start at (0,0) with next move cost = 1
    distArr[start] = 0;                                 // time zero at start

    for (int iter = 0; iter < totalStates; ++iter) {        // classic O(V^2) Dijkstra
        int u = -1, best = INF;                         // choose the min-distance unvisited node
        for (int s = 0; s < totalStates; ++s)
            if (!used[s] && distArr[s] < best) { best = distArr[s]; u = s; }
        if (u == -1) break;                     // no more reachable nodes
        used[u] = true;                        // finalize u

        int cell = u / 2, p = u % 2;            // unpack: cell index and parity
        int i = cell / m, j = cell % m;           // row and col

        for (int k = 0; k < 4; ++k) {             // try 4 neighbors
            int ni = i + di[k], nj = j + dj[k];     // neighbor coords
            if (ni < 0 || nj < 0 || ni >= n || nj >= m) continue; // skip outside grid

            int travel = (p == 0 ? 1 : 2);              // this move’s cost by parity
            int startMove = distArr[u];               // earliest time we could start moving
            if (startMove < moveTime[ni][nj])        // must not start toward neighbor too early
                startMove = moveTime[ni][nj];        // wait in current cell until allowed
            int arrive = startMove + travel;         // arrival time after taking the move

            int v = ID(ni, nj, p ^ 1);              // next node: same cell, flipped parity
            if (arrive < distArr[v])               // relax if better
                distArr[v] = arrive;                 // record best known time
        }
    }
    int goal0 = distArr[ID(n-1, m-1, 0)];         // best if next step at goal would cost 1
    int goal1 = distArr[ID(n-1, m-1, 1)];             // best if next step at goal would cost 2
    return (goal0 < goal1 ? goal0 : goal1);           // minimum of the two
}


/*
Example 1:
2 2
0 4
4 4

Expected output: 7

Example 2:
2 4
0 0 0 0
0 0 0 0

Expected output: 6
*/
int main() {
    cin >> n >> m;                               // read grid size
    for (int i = 0; i < n; ++i)                    // read moveTime matrix
        for (int j = 0; j < m; ++j)
            cin >> moveTime[i][j];

    cout << dijkstra_grid() << "\n";           // output answer
    return 0;                                     
}

