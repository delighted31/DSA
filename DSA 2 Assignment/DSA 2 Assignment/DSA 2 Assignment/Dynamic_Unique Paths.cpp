/*There is a robot on an m x n grid. The robot is initially located at the top-left corner 
(i.e., grid[0][0]). The robot tries to move to the bottom-right corner (i.e., grid[m - 1][n - 1]).
 The robot can only move either down or right at any point in time.

Given the two integers m and n, return the number of possible unique paths that the robot can take
 to reach the bottom-right corner.

The test cases are generated so that the answer will be less than or equal to 2 * 109.

Example 1:

Input: m = 3, n = 7
Output: 28

Example 2:

Input: m = 3, n = 2
Output: 3
Explanation: From the top-left corner, there are a total of 3 ways to reach the bottom-right corner:
1. Right -> Down -> Down
2. Down -> Down -> Right
3. Down -> Right -> Down
*/

 
#include <iostream>         
using namespace std;       

int main() {
    int m, n;                               //  grid size: m rows, n cols
    cin >> m >> n;                          // read m and n

    int* dp = new int[n];                   //  dp[j] = ways to reach current row, column j
    for (int j = 0; j < n; ++j) dp[j] = 1;  //  base row: only move right → exactly 1 way to each cell

    for (int i = 1; i < m; ++i) {           //  process rows 1..m-1
        for (int j = 1; j < n; ++j) {       //  columns 1..n-1
            dp[j] = dp[j] + dp[j - 1];      //  dp[j] (from up) + dp[j-1] (from left)
        }
    }

    cout << dp[n - 1] << '\n';              //  bottom-right cell answer
    delete[] dp;                        
    return 0;                             
}
