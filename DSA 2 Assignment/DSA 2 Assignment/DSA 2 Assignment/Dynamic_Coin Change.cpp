/*You are given an integer array coins representing coins of different denominations and an integer 
amount representing a total amount of money.

Return the fewest number of coins that you need to make up that amount. If that amount of money 
cannot be made up by any combination of the coins, return -1.

You may assume that you have an infinite number of each kind of coin.

Example 1:

Input: coins = [1,2,5], amount = 11
Output: 3
Explanation: 11 = 5 + 5 + 1
Example 2:

Input: coins = [2], amount = 3
Output: -1
Example 3:

Input: coins = [1], amount = 0
Output: 0
*/


#include <iostream>     
using namespace std;   

int main() {
    int n;                        //  number of coin types
    cin >> n;                  
    if (!cin) return 0;           //  guard bad input

    int* coin = new int[n];       //  coin denominations (no vector)
    for (int i = 0; i < n; ++i)   //  read coins
        cin >> coin[i];

    int amount;                   //  target amount
    cin >> amount;                //  read amount

    if (amount == 0) {            //  zero sum needs zero coins
        cout << 0 << '\n';
        delete[] coin;
        return 0;
    }

    const int INF = 1000000000;   //  a big number = "impossible"
    int* dp = new int[amount + 1];//  dp[x] = min coins to make x
    for (int x = 0; x <= amount; ++x)
        dp[x] = INF;              //  init as impossible
    dp[0] = 0;                    // base case

    for (int x = 1; x <= amount; ++x) {       //  build answers up to amount
        for (int i = 0; i < n; ++i) {         //  try each coin
            int c = coin[i];                  //  denomination
            if (c <= 0) continue;             //  ignore nonpositive coins (safety)
            if (x >= c && dp[x - c] != INF) { //  can we extend a valid smaller sum?
                int cand = dp[x - c] + 1;     //  use one coin c
                if (cand < dp[x]) dp[x] = cand; //  keep best
            }
        }
    }

    int ans = (dp[amount] == INF) ? -1 : dp[amount]; //  final answer
    cout << ans << '\n';              

    delete[] coin;                    
    delete[] dp;                      
    return 0;                         
}
