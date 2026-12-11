// [01] Compute Fibonacci numbers with bottom-up DP (array), console I/O.
#include <iostream>                    // [02] cin/cout
using namespace std;                   // [03]

// [04] Return F(n) using a DP table on the heap (no vector).
long long fib_dp(int n) {              // [05]
    long long* dp = new long long[n + 1]; // [06] allocate n+1 cells: dp[0..n]
    dp[0] = 0;                         // [07] base: F(0) = 0
    if (n >= 1) dp[1] = 1;             // [08] base: F(1) = 1 (guard n=0)

    for (int i = 2; i <= n; ++i) {     // [09] fill table left→right
        dp[i] = dp[i - 1] + dp[i - 2]; // [10] recurrence: F(i)=F(i-1)+F(i-2)
    }

    long long ans = dp[n];             // [11] grab the answer before freeing
    delete[] dp;                       // [12] release heap memory
    return ans;                        // [13]
}

int main() {                           // [14] console driver
    ios::sync_with_stdio(false);       // [15] faster I/O (optional)
    cin.tie(nullptr);                  // [16]

    int t;                             // [17] number of test cases
    if (!(cin >> t)) return 0;         // [18] exit cleanly if no input

    while (t--) {                      // [19] process t queries
        int n;                         // [20] read n
        cin >> n;                      // [21]
        cout << fib_dp(n) << '\n';     // [22] print F(n)
    }
    return 0;                          // [23]
}
