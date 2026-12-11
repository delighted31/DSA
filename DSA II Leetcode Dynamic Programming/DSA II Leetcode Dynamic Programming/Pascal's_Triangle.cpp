// [01] Pascal's Triangle — bottom-up DP, console I/O, no <vector>, with full explanations
// [02] ----------------------------------------------------------------------------
// [03] What we build: a *ragged* (jagged) 2-D array on the heap.
// [04]   tri is long long** (array of row pointers). Row r has r+1 elements.
// [05] DP rule (Pascal's identity):
// [06]   tri[r][0] = tri[r][r] = 1               // edges are 1
// [07]   tri[r][c] = tri[r-1][c-1] + tri[r-1][c] // interior is sum of two above
// [08] Complexity: Time O(n^2), Space O(n^2). Safe for numRows ≤ 30 with long long.
// [09] ----------------------------------------------------------------------------

#include <iostream>                      // [10] cin/cout
using namespace std;                     // [11] avoid std:: prefix for brevity

// [12] Build triangle as a ragged array on the heap and return its base pointer.
// [13] Each tri[r] is a separate heap array of size (r+1).
long long** buildPascal(int n) {         // [14]
    if (n <= 0) return nullptr;          // [15] guard: nothing to build

    long long** tri = new long long*[n]; // [16] allocate array of n row pointers

    for (int r = 0; r < n; ++r) {        // [17] construct row r
        tri[r] = new long long[r + 1];   // [18] row r has r+1 entries (ragged growth)

        tri[r][0] = 1;                   // [19] left edge = 1
        tri[r][r] = 1;                   // [20] right edge = 1

        // [21] fill only interior cells; for r=0 or r=1 this loop doesn't run (no interior)
        for (int c = 1; c < r; ++c) {    // [22]
            // [23] DP: value = above-left + above-right (both in previous row)
            tri[r][c] = tri[r - 1][c - 1] + tri[r - 1][c]; // [24]
        }
    }
    return tri;                          // [25] caller owns the heap memory
}

// [26] Pretty-print the triangle in a JSON-like list of lists.
// [27] Format: [[1],[1,1],[1,2,1],...]
void printPascal(long long** tri, int n) {   // [28]
    if (n <= 0) { cout << "[]\n"; return; }  // [29] consistent with buildPascal guard

    cout << "[";                              // [30] open outer list
    for (int r = 0; r < n; ++r) {             // [31] each row
        cout << "[";                          // [32] open row
        for (int c = 0; c <= r; ++c) {        // [33] row r has r+1 items (0..r)
            cout << tri[r][c];                // [34] print value
            if (c < r) cout << ",";           // [35] commas between items, no trailing comma
        }
        cout << "]";                          // [36] close row
        if (r < n - 1) cout << ",";           // [37] commas between rows, no trailing comma
    }
    cout << "]\n";                             // [38] close outer list + newline
}

// [39] Free all heap allocations to avoid memory leaks.
void freePascal(long long** tri, int n) {     // [40]
    if (!tri) return;                         // [41] nothing to free
    for (int r = 0; r < n; ++r)               // [42] free each row first
        delete[] tri[r];                      // [43]
    delete[] tri;                             // [44] then free the row-pointer array
}

// [45] Main: read test cases, build + print + free per test case.
int main() {                                  // [46]
    ios::sync_with_stdio(false);              // [47] faster I/O
    cin.tie(nullptr);                         // [48] decouple cin from cout flushes

    int t;                                    // [49] number of test cases
    if (!(cin >> t)) return 0;                // [50] input failed (EOF/bad) → exit

    while (t--) {                             // [51] process each test case
        int numRows;                          // [52]
        cin >> numRows;                       // [53] read desired number of rows

        // [54] Build → Print → Free (RAII isn’t used; we manage heap manually)
        long long** tri = buildPascal(numRows); // [55]
        printPascal(tri, numRows);              // [56]
        freePascal(tri, numRows);               // [57]
    }
    return 0;                                 // [58] success
}

/*
Input:     First line t (number of test cases), then t lines with numRows.

Example input:
1
5

Example output:
[[1],[1,1],[1,2,1],[1,3,3,1],[1,4,6,4,1]]

[60] ------------------------------ QUICK NOTES ---------------------------------
* Ragged array: tri is long long**; each tri[r] has size r+1 (saves space vs. rectangle).
* Bounds safety: interior loop runs only for 1 ≤ c ≤ r-1; for r ∈ {0,1} it does nothing.
* DP identity: C(r,c) = C(r-1,c-1) + C(r-1,c); edges C(r,0)=C(r,r)=1.
* For LeetCode constraints (numRows ≤ 30), long long is plenty.
*/
