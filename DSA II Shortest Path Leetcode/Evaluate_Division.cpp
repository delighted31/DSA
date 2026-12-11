/*You are given an array of variable pairs equations and an array of real numbers values, where equations[i] = [Ai, Bi] 
and values[i]
 represent the equation Ai / Bi = values[i]. Each Ai or Bi is a string that represents a single variable.

You are also given some queries, where queries[j] = [Cj, Dj] represents the jth query where you must find the answer for
 Cj / Dj = ?.

Return the answers to all queries. If a single answer cannot be determined, return -1.0.

Note: The input is always valid. You may assume that evaluating the queries will not result in division by zero and that
 there is no 
contradiction.

Note: The variables that do not occur in the list of equations are undefined, so the answer cannot be determined for 
them.*/

#include <iostream>      
#include <iomanip>       // [02] for fixed << setprecision
#include <string>      
using namespace std;     

// --------------------- graph limits (adjust if needed) -----------------------
const int MAXV = 500;    // [05] max distinct variables we’ll allow
const int MAXE = 4000;   // [06] max directed edges (2 per equation)

// --------------------- graph storage (forward-star, no vector) ---------------
int headArr[MAXV];       // [07] headArr[u] = first edge index out of u, -1 if none
int toArr[MAXE];         // [08] toArr[e]   = destination vertex of edge e
int nextArr[MAXE];       // [09] nextArr[e] = next edge index from same u
double wArr[MAXE];       // [10] wArr[e]    = weight (ratio) along edge e
int edgeCnt = 0;         // [11] how many edges have been added

// --------------------- name → id mapping without maps/vectors -----------------
string nameList[MAXV];   // [12] store each seen variable name
int nameCnt = 0;         // [13] how many distinct names we have

// find existing id or create a new one
int get_id(const string& s) {         
    for (int i = 0; i < nameCnt; ++i)  // [15] linear search (small inputs OK)
        if (nameList[i] == s)          
            return i;                 
    if (nameCnt >= MAXV) return -1;    // [18] guard overflow
    nameList[nameCnt] = s;             // [19] store new name
    return nameCnt++;                  // [20] return new id, then increment
}

// add a directed edge u -> v with weight val
void add_edge(int u, int v, double val) { 
    if (edgeCnt >= MAXE) return;          // [22] guard overflow
    toArr[edgeCnt] = v;                   
    wArr[edgeCnt]  = val;              
    nextArr[edgeCnt] = headArr[u];        // [25] link to previous first edge
    headArr[u] = edgeCnt;                 // [26] new edge becomes first
    ++edgeCnt;                           
}

// BFS that multiplies weights along the path.
// Returns true and sets ans if dst is reachable; otherwise false.
bool bfs_product(int src, int dst, double &ans) {  
    if (src == -1 || dst == -1) return false;      // [29] unknown variables
    if (src == dst) { 
        ans = 1.0; return true;   // [30] x/x = 1 if x exists
        }    

    // ---- simple array-based queue (no <queue>, no vector) ----
    int q[MAXV];                    // [31] queue storage
    int qh = 0, qt = 0;             // [32] head & tail indices

    bool vis[MAXV];                 // [33] visited flags
    double val[MAXV];               // [34] accumulated product from src to node
    for (int i = 0; i < MAXV; ++i) { 
        vis[i] = false; val[i] = 0.0; 
        } 

    vis[src] = true;               
    val[src] = 1.0;                 // [37] product at source is 1
    q[qt++] = src;                  // [38] enqueue src

    while (qh < qt) {               // [39] while queue not empty
        int u = q[qh++];            // [40] dequeue
        // iterate all edges u -> v
        for (int e = headArr[u]; e != -1; e = nextArr[e]) { 
            int v = toArr[e];      
            if (!vis[v]) {         
                vis[v] = true;      
                val[v] = val[u] * wArr[e]; // [45] multiply along the edge
                if (v == dst) {     // [46] early exit if reached destination
                    ans = val[v]; 
                    return true;   
                }
                q[qt++] = v;        // [49] enqueue for further expansion
            }
        }
    }
    return false;                   // [50] no path from src to dst
}

int main() {                               
    // init graph heads to -1 (no edges yet)
    for (int i = 0; i < MAXV; ++i) 
    headArr[i] = -1; 

    int n;                                   // [53] number of equations
    if (!(cin >> n)) return 0;             

    for (int i = 0; i < n; ++i) {          
        string A, B;                         
        double v;                            
        cin >> A >> B >> v;                  // [58] read "A B value"
        int a = get_id(A);                   // [59] map names to ids
        int b = get_id(B);                 
        add_edge(a, b, v);                   // [61] A -> B (v)
        add_edge(b, a, 1.0 / v);             // [62] B -> A (1/v)
    }

    int q;                                   // [63] number of queries
    cin >> q;                                
    cout << fixed << setprecision(1);        // [65] stable numeric format

    for (int i = 0; i < q; ++i) {           
        string C, D;                       
        cin >> C >> D;                       // [68] read "C D"
        int c = -1, d = -1;                  // [69]
        // try to find existing ids (don’t create new ones for unknowns)
        for (int k = 0; k < nameCnt; ++k) {  
            if (nameList[k] == C) c = k;     
            if (nameList[k] == D) d = k;     
        }
        double ans;                        
        if (bfs_product(c, d, ans))        
            cout << ans << "\n";           
        else
            cout << -1.0 << "\n";            
    }
    return 0;                                 
}
