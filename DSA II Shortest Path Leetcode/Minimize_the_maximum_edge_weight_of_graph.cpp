/*You are given two integers, n and threshold, as well as a directed weighted
 graph of n nodes numbered from 0 to n - 1. The graph is represented by a 2D
  integer array edges, where edges[i] = [Ai, Bi, Wi] indicates that there is
   an edge going from node Ai to node Bi with weight Wi.

You have to remove some edges from this graph (possibly none), so that it 
satisfies the following conditions:

Node 0 must be reachable from all other nodes.
The maximum edge weight in the resulting graph is minimized.
Each node has at most threshold outgoing edges.
Return the minimum possible value of the maximum edge weight after removing
 the necessary edges. If it is impossible for all conditions to be
  satisfied, return -1.*/


#include <iostream>     
#include <cstring>      
#include <algorithm>    
#include <cstdlib>       
using namespace std;     

// [07] ------------------- Limits (tune if your judge is larger) ---------------
const int MAXV = 200000 + 5;   // [08] max number of nodes (n)
const int MAXE = 400000 + 5;   // [09] max number of edges (m), a bit of slack

// [10] ------------------- Forward-star storage for REVERSED graph -------------
int headArr[MAXV];             // [11] headArr[u] = first edge index of u, -1 if none
int toArr[MAXE];               // [12] toArr[e]   = destination node of edge e
int wArr[MAXE];                // [13] wArr[e]    = weight of edge e
int nextArr[MAXE];             // [14] nextArr[e] = next edge index from the same u
int edgeCnt = 0;               // [15] how many edges we have stored

// [16] ------------------- Add one reversed edge (v->u) ------------------------
//      Original input gives an edge A->B with weight W.
//      We store B->A so we can BFS from 0 backward to everyone.
 void addEdge(int u, int v, int w) {   // [17] add edge u->v (already reversed)
    toArr[edgeCnt] = v;                      // [18] destination of this edge
    wArr[edgeCnt]  = w;                      // [19] its weight
    nextArr[edgeCnt] = headArr[u];           // [20] link previous first edge of u
    headArr[u] = edgeCnt;                    // [21] new head for u is this edge
    edgeCnt++;                               // [22] increment global edge counter
}

// [23] ------------------- Simple array queue for BFS (no STL queue) -----------
int qArr[MAXV];            // [24] circular queue storage
int qHead, qTail;          // [25] queue head/tail indices

// [26] ------------------- BFS feasibility under max edge weight W -------------
//      Keep only edges with weight <= W. From node 0, mark all reachable
//      nodes in the reversed graph. If every node gets marked -> feasible.
bool feasible(int n, int W) {                 // [27] n = number of nodes, W = cap
     int vis[MAXV];                     // [28] visited flags
    memset(vis, 0, n * sizeof(int));          // [29] clear only first n entries
                                            //here memset is a fast way to reset the visited
                                            // array to zeros for the first n nodes.
/*memset is a C function that fills raw bytes
 of a memory region with a single byte value.*/

    qHead = qTail = 0;                        // [30] reset queue
    vis[0] = 1;                               // [31] start from node 0
    qArr[qTail++] = 0;                        // [32] push 0

    while (qHead < qTail) {                   // [33] standard BFS loop
        int u = qArr[qHead++];                // [34] pop front
        for (int e = headArr[u]; e != -1; e = nextArr[e]) {  // [35] traverse edges
            if (wArr[e] > W) continue;        // [36] skip edges heavier than W
            int v = toArr[e];                 // [37] neighbor
            if (!vis[v]) {                    // [38] not yet visited?
                vis[v] = 1;                   // [39] mark visited
                qArr[qTail++] = v;            // [40] push into queue
            }
        }
    }

    // [41] After BFS, check if ALL nodes were reached (can reach 0 in original).
    for (int i = 0; i < n; ++i)               // [42] scan all nodes
        if (!vis[i])                          // [43] someone cannot reach 0
            return false;                     // [44] => not feasible

    return true;                              // [45] everyone reaches 0 under cap W
}

// [46] ------------------- Main: binary search over distinct weights -----------
/*
[Sample Input 1]
5 6 2
1 0 1
2 0 2
3 0 1
4 3 1
2 1 1
2 0 2

Expected output: 1

[Sample Input 2]
5 6 1
0 1 1
0 2 2
0 3 1
0 4 1
1 2 1
1 4 1

Expected output: -1

[Sample Input 3]
5 6 1
1 2 1
1 3 3
1 4 5
2 3 2
3 4 2
4 0 1

Expected output: 2
*/
int main() {
   
    int n, m, threshold;                      // [49] n nodes, m edges, degree cap
    // [50] Input format (see sample below in comments):
    //     n m threshold
    //     A1 B1 W1
    //     ...
    //     Am Bm Wm
    if (!(cin >> n >> m >> threshold))        // [51] read header; bail if bad input
        return 0;                             // [52] nothing to do

    // [53] If threshold == 0 and n > 1, no one can move -> impossible.
    if (threshold == 0 && n > 1) {            // [54] special-case per problem logic
        cout << -1 << "\n";                   // [55] print -1
        return 0;                             // [56] done
    }

    // [57] Initialize reversed graph heads to -1.
    for (int i = 0; i < n; ++i) headArr[i] = -1;  // [58] clear heads
    edgeCnt = 0;                               // [59] clear edge count

     int ws[MAXE];                      // [60] store all weights for sorting
    int wCount = 0;                           // [61] number of collected weights

    // [62] Read edges; build reversed graph: store B->A with weight W.
    for (int i = 0; i < m; ++i) {             // [63] loop through edges
        int A, B, W;                          // [64] edge A->B with weight W
        cin >> A >> B >> W;                   // [65] read one edge
        addEdge(B, A, W);                     // [66] store reversed edge
        ws[wCount++] = W;                     // [67] remember the weight
    }

    // [68] Sort weights and deduplicate to get candidate W values.
    sort(ws, ws + wCount);                    // [69] sort the weights
     int uniq[MAXE];                    // [70] array for unique weights
    int k = 0;                                // [71] number of unique weights
    for (int i = 0; i < wCount; ++i)          // [72] scan sorted weights
        if (i == 0 || ws[i] != ws[i - 1])     // [73] take if first or different
            uniq[k++] = ws[i];                // [74] append to unique list

    // [75] Quick infeasibility check: even with MAX weight allowed, can all reach 0?
    if (!feasible(n, uniq[k - 1])) {          // [76] try largest weight cap
        cout << -1 << "\n";                   // [77] impossible overall
        return 0;                             // [78] done
    }

    // [79] Binary search the minimal feasible W over uniq[0..k-1].
    int lo = 0;                               // [80] lowest index in uniq
    int hi = k - 1;                           // [81] highest index in uniq
    int ans = uniq[hi];                       // [82] initialize answer with max

    while (lo <= hi) {                        // [83] standard binary search
        int mid = lo + (hi - lo) / 2;         // [84] mid index to test
        int W = uniq[mid];                    // [85] candidate max edge weight
        if (feasible(n, W)) {                 // [86] if feasible under W
            ans = W;                          // [87] record better answer
            hi = mid - 1;                     // [88] try even smaller W
        } else {                              // [89] not feasible
            lo = mid + 1;                     // [90] need larger W
        }
    }

    // [91] NOTE: threshold >= 1 is always satisfiable after reachability,
    //           because you can keep at most one outgoing edge per node
    //           along some path to 0 and delete the rest.

    cout << ans << "\n";                      // [92] print the minimal max weight
    return 0;                                 // [93] all done
}


