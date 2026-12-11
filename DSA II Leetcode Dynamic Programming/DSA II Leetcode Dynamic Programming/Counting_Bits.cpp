/* [01] Counting Bits (LeetCode 338) — DP with bit trick
 *      Goal: build ans[0..n] where ans[i] = number of 1-bits in i.
 *
 *      Key recurrence (thought process):
 *        - i & (i-1) clears the lowest set bit of i.
 *        - Therefore, bits(i) = bits(i & (i-1)) + 1.
 *        - j = i & (i-1) is strictly smaller than i, so a single
 *          left→right pass fills dp for all i in O(n).
 *
 *      Complexity:
 *        Time  : O(n)
 *        Memory: O(n) (the output array)
 *
 *      Edge cases:
 *        - n = 0 → result is [0]
 *        - dp[i] always fits in int (<= 32 on 32-bit integers)
 */

#include <iostream>                  // [02] Bring in std::cin / std::cout
using namespace std;                 // [03] Avoid std:: prefix for brevity

// [04] countBits returns a HEAP array dp[0..n]. Caller must delete[] it.
int* countBits(int n, int &outLen) {             // [05] outLen is an output param
    int *dp = new int[n + 1];                    // [06] Allocate n+1 ints on HEAP
    dp[0] = 0;                                   // [07] Base: 0 has zero 1-bits

    for (int i = 1; i <= n; ++i) {               // [08] Build answers for 1..n
        // [09] Bit trick: j = i with its lowest set bit cleared
        //      Example: i=13 (1101b), i-1=12 (1100b), i&(i-1)=1100b (12).
        int j = (i & (i - 1));                   // [09]
        // [10] Since i = j plus exactly one set bit, bitcount increases by 1
        dp[i] = dp[j] + 1;                       // [10]
    }

    outLen = n + 1;                              // [11] Tell caller the length
    return dp;                                   // [12] Hand back HEAP pointer
}

int main() {                                     // [13] Program entry
    ios::sync_with_stdio(false);                 // [14] Faster C++ I/O (optional)
    cin.tie(nullptr);                            // [15] Don't auto-flush on input

    int t;                                       // [16] Number of test cases
    if (!(cin >> t)) return 0;                   // [17] Graceful exit if no input

    while (t--) {                                // [18] Process each test case
        int n;                                   // [19] Upper bound index
        cin >> n;                                // [20] Read n from console

        int len = 0;                             // [21] Will receive n+1
        int *ans = countBits(n, len);            // [22] Compute dp[0..n] on HEAP

        // [23] Pretty-print exactly like LeetCode: [a,b,c,...]
        cout << '[';                             // [23]
        for (int i = 0; i < len; ++i) {          // [24] Iterate 0..n
            cout << ans[i];                      // [25] Print the bitcount
            if (i + 1 < len) cout << ',';        // [26] Comma between elements
        }
        cout << "]\n";                           // [27] Close bracket + newline

        delete[] ans;                            // [28] IMPORTANT: free HEAP memory
    }

    return 0;                                    // [29] Normal termination
}

/* Quick trace example (not executed, just for understanding):
 *   Input:
 *     t=1
 *     n=5
 *   DP fill:
 *     dp[0]=0
 *     i=1: j=1&0=0  → dp[1]=dp[0]+1=1
 *     i=2: j=2&1=0  → dp[2]=dp[0]+1=1
 *     i=3: j=3&2=2  → dp[3]=dp[2]+1=2
 *     i=4: j=4&3=0  → dp[4]=dp[0]+1=1
 *     i=5: j=5&4=4  → dp[5]=dp[4]+1=2
 *   Output: [0,1,1,2,1,2]
 */
