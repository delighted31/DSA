/*
You are given an array prices where prices[i] is the price of a given stock on the ith day.

You want to maximize your profit by choosing a single day to buy one stock and choosing a different
 day in the future to sell that stock.

Return the maximum profit you can achieve from this transaction. If you cannot achieve any profit, return 0.

Example 1:

Input: prices = [7,1,5,3,6,4]
Output: 5
Explanation: Buy on day 2 (price = 1) and sell on day 5 (price = 6), profit = 6-1 = 5.
Note that buying on day 2 and selling on day 1 is not allowed because you must buy before you sell.
Example 2:

Input: prices = [7,6,4,3,1]
Output: 0
Explanation: In this case, no transactions are done and the max profit = 0.
*/



#include <iostream>   
#include <climits>     
using namespace std;   

// Compute max profit from a single buy-sell transaction
int maxProfit(int* a, int n) {         //  a = prices array, length n
    if (n <= 1) return 0;              //  need at least 2 days to buy+sell

    int min_so_far = a[0];             //  cheapest price seen so far
    int best = 0;                      //  best profit found so far (>=0)

    for (int i = 1; i < n; ++i) {      //  scan days 1..n-1
        int profit_today = a[i] - min_so_far; //  sell today after buying cheapest earlier
        if (profit_today > best)       //  better than previous best?
            best = profit_today;       //  keep the new best

        if (a[i] < min_so_far)         //  is today a new cheapest buy day?
            min_so_far = a[i];         //  update the running minimum
    }
    return best;                        //  if never positive, returns 0
}

int main() {                            //  read input from console
    int n;                              //  number of days
    if (!(cin >> n)) return 0;          //  graceful exit if no input

    int* prices = new int[n];           //  dynamic array (no vector)
    for (int i = 0; i < n; ++i)         //  read n prices
        cin >> prices[i];

    int ans = maxProfit(prices, n);     //  compute answer
    cout << ans << "\n";                //  print result

    delete[] prices;                 
    return 0;                         
}
