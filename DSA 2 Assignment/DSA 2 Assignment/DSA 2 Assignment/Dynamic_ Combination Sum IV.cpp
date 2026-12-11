/*Given an array of distinct integers nums and a target integer target, return the number of possible
 combinations that add up to target.

The test cases are generated so that the answer can fit in a 32-bit integer.

Example 1:

Input: nums = [1,2,3], target = 4
Output: 7
Explanation:
The possible combination ways are:
(1, 1, 1, 1)
(1, 1, 2)
(1, 2, 1)
(1, 3)
(2, 1, 1)
(2, 2)
(3, 1)
Note that different sequences are counted as different combinations.
Example 2:

Input: nums = [9], target = 3
Output: 0
*/


#include <iostream>       
using namespace std;         
int main() {
    int n;         //  number of values in nums
    cin >> n;                  
    if (!cin) return 0;          

    int* nums = new int[n];       //  store nums 
    for (int i = 0; i < n; ++i) { //  read nums[i]
        cin >> nums[i];
    }

    int target;                   
    cin >> target;              

    int* dp = new int[target + 1]; //  dp[x] = ways to make sum x
    for (int x = 0; x <= target; ++x) dp[x] = 0; //  init all to 0
    dp[0] = 1;                     //  one way to make 0: empty sequence

    for (int x = 1; x <= target; ++x) { //  build answers up to target
        int ways = 0;                    //  accumulator for dp[x]
        for (int i = 0; i < n; ++i) {    //  try placing nums[i] last
            int v = nums[i];            //  coin value
            if (v <= x) {               //  valid contribution
                ways += dp[x - v];      //  append v after sequences of x-v
            }
        }
        dp[x] = ways;                   //  finalize dp[x]
    }

    cout << dp[target] << '\n';        //  print number of sequences

    delete[] nums;                    
    delete[] dp;                      
    return 0;                       
}
