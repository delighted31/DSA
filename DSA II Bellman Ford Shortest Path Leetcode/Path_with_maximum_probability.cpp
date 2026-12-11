/*You are given an undirected weighted graph of n nodes (0-indexed), represented by an edge list where 
edges[i] = [a, b] is an undirected edge connecting the nodes a and b with a probability of success of traversing that edge succProb[i].

Given two nodes start and end, find the path with the maximum probability of success to go from start to end and 
return its success probability.

If there is no path from start to end, return 0. Your answer will be accepted if it differs from the correct
 answer by at most 1e-5.*/


#include <iostream>    
#include <iomanip>     
using namespace std;   

// [05] ---- Limits ----
const int MAXV = 1000;     // [06] max vertices
const int MAXE = 20000;    // [07] max directed edges we will store

// [08] ---- Edge (now stores probability) ----
struct Edge {              
    int u, v;              // [10] u -> v
    double p;              // [11] success probability along the edge (0..1)
};

// [12] ---- Storage (arrays only) ----
Edge   edges[MAXE];        // [13] edge list (we'll push both directions for undirected)
int    edgeCount = 0;      // [14] how many directed edges stored
int    parentArr[MAXV];    // [15] parentArr[x] to reconstruct the best-prob path

// [16] ---- Add one directed edge ----
void addEdge(int u, int v, double p) {   
    edges[edgeCount].u = u;              
    edges[edgeCount].v = v;             
    edges[edgeCount].p = p;            
    ++edgeCount;                       
}

// [22] ---- Add UNDIRECTED edge: push both directions ----
void addUEdge(int u, int v, double p) { 
    addEdge(u, v, p);                  
    addEdge(v, u, p);                   
}

// [26] ---- Print path start..goal using parentArr ----
void printPath(int start, int goal) {               
    // rebuild into a tiny stack (arrays only)
    int stk[MAXV], top = 0;                         
    int cur = goal;                                
    while (cur != -1) {                             
        stk[top++] = cur;                          
        if (cur == start) break;                  
        cur = parentArr[cur];                     
    }
    if (cur == -1) { cout << "(no path)"; return; }  
    for (int i = top - 1; i >= 0; --i) {             
        cout << stk[i];                            
        if (i) cout << " -> ";                    
    }
}

// [38] ---- Bellman–Ford for MAXIMUM PRODUCT path ----
//       prob[v] = best success probability from start to v.
//       Relax rule (u->v with p): if prob[u]*p > prob[v], update prob[v].
double bellmanFordMaxProb(int n, int start, int goal) { 
    static double prob[MAXV];                           
    // init
    for (int i = 0; i < n; ++i) {                        
        prob[i]     = 0.0;              // [42] "no chance yet"
        parentArr[i]= -1;                               
    }
    prob[start] = 1.0;                // [44] certainty at start

    // core BF loops: at most n-1 full passes
    for (int it = 1; it <= n - 1; ++it) {               
        bool changed = false;                         
        for (int e = 0; e < edgeCount; ++e) {           
            int u = edges[e].u;                          
            int v = edges[e].v;                       
            double p = edges[e].p;                      
            if (prob[u] > 0.0) {                      // [51] only if u is reachable
                double cand = prob[u] * p;           // [52] product through u
                if (cand > prob[v]) {                // [53] better than current best?
                    prob[v] = cand;                 // [54] update
                    parentArr[v] = u;               // [55] track path
                    changed = true;                    
                }
            }
        }
        if (!changed) break;                 // [57] early stop if stable
    }

    // No need for negative-cycle check: probabilities are 0..1, so no >1 gain loops.
    return prob[goal];                       // [58] 0.0 if unreachable
}

// [59] ---- main: console I/O ----
// Input format (simple):
//   n m
//   m lines: u v p   (undirected, p is double in [0,1])
//   start end
int main() {                                             
    
    int n, m;                                          
    if (!(cin >> n >> m)) return 0;                   
    edgeCount = 0;                                      
    for (int i = 0; i < m; ++i) {                       
        int u, v; double p;                             
        cin >> u >> v >> p;                             
        addUEdge(u, v, p);                 // [68] undirected graph
    }
    int start, goal;                                    
    cin >> start >> goal;                              

    double ans = bellmanFordMaxProb(n, start, goal);     

    cout << fixed << setprecision(5);                    
    cout << "Max probability: " << ans << "\n";          
    cout << "Path: ";                                    
    if (ans == 0.0) cout << "(unreachable)\n";           
    else { printPath(start, goal); cout << "\n"; }      
    return 0;                                            
}
