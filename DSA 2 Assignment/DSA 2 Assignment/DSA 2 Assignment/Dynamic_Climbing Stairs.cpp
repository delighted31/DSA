/*You are climbing a staircase. It takes n steps to reach the top.

Each time you can either climb 1 or 2 steps. In how many distinct ways can you climb to the top?

Example 1:

Input: n = 2
Output: 2
Explanation: There are two ways to climb to the top.
1. 1 step + 1 step
2. 2 steps
Example 2:

Input: n = 3
Output: 3
Explanation: There are three ways to climb to the top.
1. 1 step + 1 step + 1 step
2. 1 step + 2 steps
3. 2 steps + 1 step
*/



#include <iostream>               
using namespace std;            

//  dp[i] = number of ways to reach step i (1 or 2 at a time)
//  We set dp[0]=1 by convention: one way to be at ground (take no steps).
long long climbStairsTab(int n, long long* dp) { 
    dp[0] = 1;                   //  base case: empty sequence
    if (n >= 1) dp[1] = 1;       //  base case: {1}

    for (int i = 2; i <= n; ++i) {      //  build table left→right
        dp[i] = dp[i - 1] + dp[i - 2];  //  recurrence
    }
    return dp[n];                 //  answer in the last cell
}

int main() {                     
    int t;                        //  number of test cases
    if (!(cin >> t)) return 0;    //  quit if no input
    while (t--) {                 //  process t cases
        int n;                    
        cin >> n;                 

        long long* dp = new long long[n + 1]; //  raw array (no vector)
        long long ans = climbStairsTab(n, dp); 

        // print the filled table 0..n
        for (int i = 0; i <= n; ++i) {  
            if (i) cout << ' ';        
            cout << dp[i];           
        }
        cout << '\n';                 

        cout << ans << '\n';            // print the final answer

        delete[] dp;                  
    }
    return 0;                        
}
