// [01] Tabulation for Climbing Stairs: fill the DP array
#include <iostream>               // [02]
using namespace std;              // [03]

// [05] dp[i] = number of ways to reach step i (1 or 2 at a time)
// [06] We set dp[0]=1 by convention: one way to be at ground (take no steps).
long long climbStairsTab(int n, long long* dp) { // [07]
    dp[0] = 1;                   // [08] base case: empty sequence
    if (n >= 1) dp[1] = 1;       // [09] base case: {1}

    for (int i = 2; i <= n; ++i) {      // [11] build table left→right
        dp[i] = dp[i - 1] + dp[i - 2];  // [12] recurrence
    }
    return dp[n];                 // [14] answer in the last cell
}

int main() {                     
    int t;                        // [21] number of test cases
    if (!(cin >> t)) return 0;    // [22] quit if no input
    while (t--) {                 // [23] process t cases
        int n;                    // [24]
        cin >> n;                 // [25]

        long long* dp = new long long[n + 1]; // [27] raw array (no vector)
        long long ans = climbStairsTab(n, dp); // [28]

        // print the filled table 0..n
        for (int i = 0; i <= n; ++i) {  // [31]
            if (i) cout << ' ';         // [32]
            cout << dp[i];              // [33]
        }
        cout << '\n';                   // [34]

        cout << ans << '\n';            // [36] print the final answer

        delete[] dp;                    // [38] free heap memory
    }
    return 0;                           // [40]
}
