/*Given an integer array nums, return the length of the longest strictly increasing subsequence.

Example 1:

Input: nums = [10,9,2,5,3,7,101,18]
Output: 4
Explanation: The longest increasing subsequence is [2,3,7,101], therefore the length is 4.
Example 2:

Input: nums = [0,1,0,3,2,3]
Output: 4
Example 3:

Input: nums = [7,7,7,7,7,7,7]
Output: 1
*/


#include <iostream>      
using namespace std;     

int main() {
    int n;                        //  number of elements
    cin >> n;                 
    if (!cin) return 0;           //  input guard

    if (n <= 0) {                 //  empty array → LIS length = 0
        cout << 0 << '\n';
        return 0;
    }

    int* a  = new int[n];         //  numbers (no vector)
    int* dp = new int[n];         //  dp[i] = LIS ending at i

    for (int i = 0; i < n; ++i) { //  read the array
        cin >> a[i];
    }

    int ans = 1;                  //  at least one element → LIS ≥ 1
    for (int i = 0; i < n; ++i) { //  compute dp for each i
        dp[i] = 1;                //  element by itself
        for (int j = 0; j < i; ++j) {          //  check all previous
            if (a[j] < a[i]) {                 //  strictly increasing
                int cand = dp[j] + 1;          //  extend LIS ending at j
                if (cand > dp[i]) dp[i] = cand;//  keep best for i
            }
        }
        if (dp[i] > ans) ans = dp[i];          //  track global maximum
    }

    cout << ans << '\n';           //  print LIS length

    delete[] a;                   
    delete[] dp;              
    return 0;                   
}
