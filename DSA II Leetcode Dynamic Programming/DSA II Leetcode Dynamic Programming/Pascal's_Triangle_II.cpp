// [01] Pascal's Triangle II — build ONLY the k-th row using 1-D DP (RIGHT→LEFT).
// [02] Requirements you asked for: console input, no <vector>, line-by-line explanations.
// [03]
// [04] THEORY (why this works):
// [05]   Binomial identity (Pascal): C(r,c) = C(r-1,c-1) + C(r-1,c), with edges C(r,0)=C(r,r)=1.
// [06]   We reuse ONE array "row[0..k]". After finishing outer loop r, row[0..r] holds row r.
// [07]   We MUST update interior from RIGHT→LEFT so we read old row (r-1) values before overwriting.
// [08]   Time O(k^2), Space O(k). Using long long is safe for rowIndex ≤ 33.
// [09] ------------------------------------------------------------------------------

#include <iostream>                          // [10] brings cin/cout
using namespace std;                         // [11] avoid std:: prefix

// [12] Build and return a heap array with the k-th row values (indices 0..k).
long long* kthPascalRow(int k) {             // [13] caller must delete[] the returned pointer
    long long* row = new long long[k + 1];   // [14] allocate k+1 cells on the HEAP
    for (int i = 0; i <= k; ++i) row[i] = 0; // [15] init to 0 (safety; not strictly necessary)
    row[0] = 1;                               // [16] base: row 0 is [1]

    // [17] Outer loop: transform row to represent row r after each iteration (r = 1..k)
    for (int r = 1; r <= k; ++r) {            // [18]
        row[r] = 1;                           // [19] set right edge C(r,r)=1; also extends valid range to index r
        // [20] Inner loop: fill interior indices c = 1..r-1, RIGHT→LEFT to preserve old values
        for (int c = r - 1; c >= 1; --c) {    // [21]
            // [22] At this moment:
            //      row[c]   holds C(r-1,c)   (old value from previous row)
            //      row[c-1] holds C(r-1,c-1)
            //      We overwrite row[c] with C(r,c) = C(r-1,c) + C(r-1,c-1)
            row[c] = row[c] + row[c - 1];     // [23] Pascal’s identity in-place
        }
        // [24] row[0] naturally remains 1 for all r (left edge), so no write needed here.
    }
    return row;                                // [25] give heap pointer back to caller
}

// [26] Print the row in the exact format: [a,b,c,...]
void printRow(long long* row, int k) {        // [27]
    cout << "[";                               // [28]
    for (int c = 0; c <= k; ++c) {             // [29] iterate all entries
        cout << row[c];                         // [30] value
        if (c < k) cout << ",";                // [31] commas between items; none after last
    }
    cout << "]\n";                               // [32] close bracket + newline
}

int main() {                                    // [33] program entry
                        // [35] avoid unnecessary flushes

    int t;                                       // [36] number of test cases
    if (!(cin >> t)) return 0;                   // [37] if no input, exit cleanly

    while (t--) {                                // [38] process each query
        int rowIndex;                            // [39] 0-indexed target row
        cin >> rowIndex;                         // [40]

        long long* row = kthPascalRow(rowIndex); // [41] build k-th row on HEAP
        printRow(row, rowIndex);                 // [42] output in [..] format
        delete[] row;                            // [43] free heap memory (no leaks)
    }
    return 0;                                    // [44] success
}

/*
[45] -------------------------- HOW TO RUN ---------------------------
Input:    First line t (number of test cases), then t lines each with rowIndex.

Example input:
1
3

Example output:
[1,3,3,1]
*/
