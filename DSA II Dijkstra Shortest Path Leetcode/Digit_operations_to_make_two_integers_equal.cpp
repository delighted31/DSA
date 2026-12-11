/*You are given two integers n and m that consist of the same number of digits.

You can perform the following operations any number of times:

Choose any digit from n that is not 9 and increase it by 1.
Choose any digit from n that is not 0 and decrease it by 1.
The integer n must not be a prime number at any point, including its original value
 and after each operation.

The cost of a transformation is the sum of all values that n takes throughout the
 operations performed.

Return the minimum cost to transform n into m. If it is impossible, return -1.*/



#include <iostream>     
#include <climits>     
#include <cmath>        
using namespace std;     

// [06] ------------------- Limits & "infinity" --------------------------------
//      Support up to 6 digits (≤ 999,999) so arrays stay manageable.
const int MAX_STATES = 1000000;         // [07] indices 0..1,000,000 used for caches
const int INF = INT_MAX;                // [08] big value representing unreachable

// [09] ------------------- Global arrays (no vector used) ---------------------
//      We index states directly by their integer value (e.g., state 12345).
int  distArr[MAX_STATES + 1];           // [10] best known cost to reach state x
bool usedArr[MAX_STATES + 1];           // [11] whether state x is finalized in Dijkstra

// [12] ------------------- Lazy primality cache (replaces sieve) --------------
//      primeKnown[x] = 1 if we've checked x before; primeVal[x] = 1 if prime.
//      Use char to save memory (0/1 values).
static char primeKnown[MAX_STATES + 1]; // [13] 0 = unknown, 1 = cached
static char primeVal  [MAX_STATES + 1]; // [14] 0 = not prime, 1 = prime

// [15] Fast-ish primality: 6k±1 trial division with caching; works well for ≤ 1e6.
inline bool isPrimeLazy(int x) {                 // [16] check primality on demand
    if (x < 2) return false;                     // [17] 0 and 1 are not prime
    if (primeKnown[x]) return primeVal[x];       // [18] if cached, return immediately

    // [19] quick even/3 checks to short-circuit common cases
    if (x % 2 == 0) {                            // [20] even numbers
        primeKnown[x] = 1;                       // [21] mark as known
        primeVal[x]   = (x == 2);                // [22] only 2 is prime among evens
        return primeVal[x];                    
    }
    if (x % 3 == 0) {                            // [24] divisible by 3
        primeKnown[x] = 1;                     
        primeVal[x]   = (x == 3);                // [26] only 3 itself is prime
        return primeVal[x];                    
    }

    // [28] check factors of the form 6k±1 up to sqrt(x)
    int i = 5;                                   // [29] first candidate 5 (i and i+2)
    while (i * i <= x) {                         // [30] stop when i > sqrt(x)
        if (x % i == 0 || x % (i + 2) == 0) {    // [31] divisible by i or i+2
            primeKnown[x] = 1;                   // [32] cache result: not prime
            primeVal[x]   = 0;                  
            return false;                     
        }
        i += 6;                                  // [35] next pair (6k±1)
    }
    primeKnown[x] = 1;                           // [36] cache as prime
    primeVal[x]   = 1;                           
    return true;                                
}

// [39] ------------------- Helpers to work with digits ------------------------
//      Extract digit at position 'pos' (0 = most significant).
int get_digit_at(int num, int L, int pos) {      
    int p10 = 1;                                  // [41] 10^(L - pos - 1)
    for (int i = 0; i < L - pos - 1; i++) p10 *= 10; 
    return (num / p10) % 10;                      // [43] isolate that digit
}

// [44] Build a new number by changing digit 'pos' to 'newDig' (0..9), keep L digits
int set_digit_at(int num, int L, int pos, int newDig) { 
    int p10 = 1;                                       // [46] place value
    for (int i = 0; i < L - pos - 1; i++) p10 *= 10;   // [47] compute 10^(L-pos-1)
    int cur = (num / p10) % 10;                        // [48] current digit there
    return num + (newDig - cur) * p10;                 // [49] adjust the number
}

// [50] ------------------- Dijkstra (array-based, no priority queue) ----------
//      States are L-digit integers in [lo, hi], excluding primes.
//      Cost rule: pay the value of every node you stand on.
//      We set dist[n] = n (pay start) and for edge u->v we add +v.
int dijkstra_min_cost(int n, int m, int L, int lo, int hi) { 
    // [52] initialize only the range we will touch
    for (int x = lo; x <= hi; x++) {             
        distArr[x] = INF;                        // [54] unknown cost = INF
        usedArr[x] = false;                      // [55] not finalized yet
    }

    // [56] if start or target is prime, transformation is invalid immediately
    if (isPrimeLazy(n) || isPrimeLazy(m)) return -1; 

    distArr[n] = n;                               // [58] pay the starting node once

    // [59] main loop: keep selecting the next best node until we break
    while (true) {                                // [60] infinite loop; exit via break
        int u = -1;                               // [61] candidate node to expand
        int best = INF;                           // [62] best distance seen so far

        // [63] pick the unfinalized non-prime node with the smallest dist
        for (int x = lo; x <= hi; x++) {          
            if (!usedArr[x] && distArr[x] < best && !isPrimeLazy(x)) { 
                best = distArr[x];                // [66] record the new best
                u = x;                            // [67] remember its index
            }
        }

        if (u == -1) break;                       // [68] nothing reachable remains
        if (u == m)  break;                       // [69] m is finalized at minimal cost
        usedArr[u] = true;                        // [70] finalize u

        // [71] generate up to 2*L neighbors by changing each digit by ±1
        for (int pos = 0; pos < L; pos++) {       
            int d = get_digit_at(u, L, pos);      // [73] current digit at position pos

            // [74] try decreasing this digit by 1 (if possible)
            if (d > 0) {                          // [75] can't go below 0
                int nd = d - 1;                   // [76] new digit after decrease
                // [77] avoid leading zero for multi-digit numbers at most-significant position
                if (!(L > 1 && pos == 0 && nd == 0)) { 
                    int v = set_digit_at(u, L, pos, nd); // [79] neighbor value
                    if (!isPrimeLazy(v)) {         // [80] primes are forbidden
                        int cand = distArr[u] + v; // [81] pay cost of node v
                        if (cand < distArr[v])     // [82] relax if better
                            distArr[v] = cand;     
                    }
                }
            }

            // [84] try increasing this digit by 1 (if possible)
            if (d < 9) {                          // [85] can't exceed 9
                int nd = d + 1;                   // [86] new digit after increase
                int v = set_digit_at(u, L, pos, nd); // [87] neighbor value
                if (!isPrimeLazy(v)) {            // [88] skip primes
                    int cand = distArr[u] + v;    // [89] pay cost of node v
                    if (cand < distArr[v])        // [90] relax if improved
                        distArr[v] = cand;       
                }
            }
        }
    }

    // [92] return answer if reachable; otherwise -1
    if (distArr[m] >= INF) return -1;             // [93] unreachable under rules
    return distArr[m];                            // [94] minimal total cost
}


// [94] ------------------- Count digits of a non-negative int -----------------
//      For 0, treat it as 1 digit.
int digits(int x) {                              
    if (x == 0) return 1;                         
    int c = 0;                                   
    while (x > 0) { x /= 10; c++; }               // [98] count divisions by 10
    return c;                                   
}

// [100] ------------------ main(): read input, run, print ---------------------
int main() {                                     
    // [102] ---- Sample inputs you can type ----
    //      10 12   -> 85
    //      4 8     -> -1
    //      6 2     -> -1
    int n, m;                                     // [103] start and target
    cout << "Enter n and m (same number of digits): "; // [104] prompt
    if (!(cin >> n >> m)) {                       // [105] read two ints
        cout << "Input error\n";                  // [106] bad input guard
        return 0;                                
    }

    int L1 = digits(n), L2 = digits(m);           // [108] digit counts
    if (L1 != L2) {                               // [109] must match per problem
        cout << -1 << "\n";                       // [110] impossible if not equal
        return 0;                                  
    }
    int L = L1;                                   // [112] use common digit length

    if (L > 6) {                                  // [113] hard cap for this array-only demo
        cout << "Too many digits for this demo (max 6)\n"; 
        return 0;                                  
    }

    // [116] compute the numeric range containing exactly L-digit numbers
    int lo = (L == 1) ? 0 : (int)pow(10, L - 1);  // [117] smallest L-digit number
    int hi = (int)pow(10, L) - 1;                 // [118] largest  L-digit number

    // [119] run Dijkstra on the implicit graph and print the minimum cost
    int ans = dijkstra_min_cost(n, m, L, lo, hi); 
    cout << ans << "\n";                          // [121] final answer
    return 0;                                    
}

