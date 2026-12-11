// [01] N-th Tribonacci Number — DP with heap array (no vector)
#include <iostream>                 // [02] for std::cin / std::cout
using namespace std;                // [03] keep code terse

// [04] dp[i] will store T_i
//      T_0=0, T_1=1, T_2=1, and T_n = T_{n-1}+T_{n-2}+T_{n-3} for n>=3
long long tribonacci_tab(int n) {                   // [05]
    long long* dp = new long long[n + 1];          // [06] allocate cells dp[0..n] on HEAP

    dp[0] = 0;                                     // [07] base case T0
    if (n >= 1) dp[1] = 1;                         // [08] base case T1 (guard n=0)
    if (n >= 2) dp[2] = 1;                         // [09] base case T2 (guard n=1)

    for (int i = 3; i <= n; ++i) {                 // [10] fill table left→right
        dp[i] = dp[i - 1] + dp[i - 2] + dp[i - 3]; // [11] recurrence: T_i = T_{i-1}+T_{i-2}+T_{i-3}
    }

    long long ans = dp[n];                         // [12] capture answer before freeing
    delete[] dp;                                   // [13] free heap memory
    return ans;                                    // [14]
}

int main() {                                       // [15]
    ios::sync_with_stdio(false);                   // [16] faster I/O (optional)
    cin.tie(nullptr);                              // [17]

    int t;                                         // [18] number of test cases
    if (!(cin >> t)) return 0;                     // [19] no input -> exit cleanly
    while (t--) {                                  // [20] handle t test cases
        int n;                                     // [21] read n
        cin >> n;                                  // [22]
        if (n < 0) {                               // [23] defensive: tribonacci undefined for negative
            cout << "Invalid\n";                   // [24]
            continue;                              // [25]
        }
        cout << tribonacci_tab(n) << '\n';         // [26] print T_n
    }
    return 0;
