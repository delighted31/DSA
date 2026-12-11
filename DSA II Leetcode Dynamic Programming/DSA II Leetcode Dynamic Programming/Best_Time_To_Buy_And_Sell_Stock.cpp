// [01] Best Time to Buy and Sell Stock (one pass DP, no vector)
#include <iostream>    // [02] for cin/cout
#include <climits>     // [03] for INT_MAX (not strictly needed here)
using namespace std;   // [04]

// [05] Compute max profit from a single buy-sell transaction
int maxProfit(int* a, int n) {         // [06] a = prices array, length n
    if (n <= 1) return 0;              // [07] need at least 2 days to buy+sell

    int min_so_far = a[0];             // [08] cheapest price seen so far
    int best = 0;                      // [09] best profit found so far (>=0)

    for (int i = 1; i < n; ++i) {      // [10] scan days 1..n-1
        int profit_today = a[i] - min_so_far; // [11] sell today after buying cheapest earlier
        if (profit_today > best)       // [12] better than previous best?
            best = profit_today;       // [13] keep the new best

        if (a[i] < min_so_far)         // [14] is today a new cheapest buy day?
            min_so_far = a[i];         // [15] update the running minimum
    }
    return best;                        // [16] if never positive, returns 0
}

int main() {                            // [17] read input from console
    int n;                              // [20] number of days
    if (!(cin >> n)) return 0;          // [21] graceful exit if no input

    int* prices = new int[n];           // [22] dynamic array (no vector)
    for (int i = 0; i < n; ++i)         // [23] read n prices
        cin >> prices[i];

    int ans = maxProfit(prices, n);     // [24] compute answer
    cout << ans << "\n";                // [25] print result

    delete[] prices;                    // [26] free heap memory
    return 0;                           // [27]
}
