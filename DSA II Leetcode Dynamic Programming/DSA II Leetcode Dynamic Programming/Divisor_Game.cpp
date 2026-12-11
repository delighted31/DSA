// [01] Divisor Game - DP + O(1) parity version (no vector, console I/O)
#include <iostream>             // [02] for cin/cout
using namespace std;            // [03]

// [04] O(n^2) DP for learning: dp[i] = can current player force a win at i?
bool aliceWinsDP(int n) {                     // [05]
    if (n <= 1) return false;                 // [06] base quick-out for n=1
    bool* dp = new bool[n + 1];               // [07] allocate dp[0..n] on heap
    dp[0] = false;                            // [08] not used, keep as false
    dp[1] = false;                            // [09] no legal move from 1

    for (int i = 2; i <= n; ++i) {            // [10] build answers bottom-up
        bool win = false;                     // [11] assume losing until we find a winning move
        for (int x = 1; x < i; ++x) {         // [12] try all possible x
            if (i % x == 0) {                 // [13] x must divide i
                if (dp[i - x] == false) {     // [14] found move to a losing state
                    win = true;               // [15] i is winning for current player
                    break;                    // [16] no need to try more x
                }
            }
        }
        dp[i] = win;                          // [17] commit result for i
    }

    bool ans = dp[n];                         // [18] result we need
    delete[] dp;                              // [19] free heap memory
    return ans;                               // [20]
}

// [21] O(1) production answer: Alice wins iff n is even
bool aliceWinsParity(int n) {                 // [22]
    return (n % 2 == 0);                      // [23]
}

int main() {                                  // [24]
    ios::sync_with_stdio(false);              // [25] speed up I/O
    cin.tie(nullptr);                         // [26]

    int t;                                    // [27] number of test cases
    if (!(cin >> t)) return 0;                // [28] handle no input

    while (t--) {                             // [29] process each test
        int n;                                // [30] the starting number
        cin >> n;                             // [31]

        // ---- choose the approach you want ----
        // bool win = aliceWinsDP(n);          // [32] study path (O(n^2))
        bool win = aliceWinsParity(n);        // [33] fast path (O(1))
        // --------------------------------------

        cout << (win ? "true" : "false") << '\n'; // [34] match problem's return
    }
    return 0;                                  // [35]
}
