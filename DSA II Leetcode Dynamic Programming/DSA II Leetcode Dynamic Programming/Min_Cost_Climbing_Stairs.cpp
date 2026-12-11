// [01] Min Cost Climbing Stairs — O(n) time, O(1) space, no vectors.
#include <iostream>     // [02] cin/cout
using namespace std;    // [03]

// [04] Compute minimal cost to reach "top" (position n).
// [05] cost: array of step costs, length n.
long long minCostClimb(const int* cost, int n) {
    // [06] dp[i] = min cost to reach position i (before any step is 0).
    long long dp_im2 = 0; // dp[0] = 0   (start before step 0)
    long long dp_im1 = 0; // dp[1] = 0   (start before step 1)

    // [07] Fill dp[2..n] using the recurrence.
    for (int i = 2; i <= n; ++i) {         // positions, not steps
        long long from_i1 = dp_im1 + cost[i - 1]; // land on (i-1) then jump to i
        long long from_i2 = dp_im2 + cost[i - 2]; // land on (i-2) then jump to i
        long long dpi = (from_i1 < from_i2) ? from_i1 : from_i2; // min of the two

        // [08] Slide the window forward: dp[i-2] <- dp[i-1], dp[i-1] <- dp[i]
        dp_im2 = dp_im1;
        dp_im1 = dpi;
    }
    return dp_im1; // [09] that's dp[n], the answer
}

int main() {                             // [10] Console program
    ios::sync_with_stdio(false);         // [11] Faster I/O (optional)
    cin.tie(nullptr);                    // [12]

    int t;                               // [13] number of test cases
    if (!(cin >> t)) return 0;           // [14] exit if no input

    while (t--) {                        // [15] process each test case
        int n;                           // [16] number of steps
        cin >> n;                        // [17]
        int* cost = new int[n];          // [18] raw array, no vector
        for (int i = 0; i < n; ++i)      // [19] read costs
            cin >> cost[i];

        cout << minCostClimb(cost, n) << '\n'; // [20] print result

        delete[] cost;                   // [21] free heap memory
    }
    return 0;                            // [22]
}
