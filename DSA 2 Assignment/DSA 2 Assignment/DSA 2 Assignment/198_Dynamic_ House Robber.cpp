/*You are a professional robber planning to rob houses along a street. Each house has a certain amount 
of money stashed, the only constraint stopping you from robbing each of them is that adjacent houses
 have security systems connected and it will automatically contact the police if two adjacent houses
  were broken into on the same night.

Given an integer array nums representing the amount of money of each house, return the maximum amount 
of money you can rob tonight without alerting the police.

Example 1:

Input: nums = [1,2,3,1]
Output: 4
Explanation: Rob house 1 (money = 1) and then rob house 3 (money = 3).
Total amount you can rob = 1 + 3 = 4.
Example 2:

Input: nums = [2,7,9,3,1]
Output: 12
Explanation: Rob house 1 (money = 2), rob house 3 (money = 9) and rob house 5 (money = 1).
Total amount you can rob = 2 + 9 + 1 = 12.
 */


#include <iostream>     
using namespace std;     

int main() {
    int n;   //number of houses
    cin >> n;                   
    if (!cin)
     return 0;           

    if (n <= 0) {    //no houses -> no money
        cout << 0 << '\n';
        return 0;
    }

    int* a = new int[n];        
    for (int i = 0; i < n; ++i)   //read amounts
        cin >> a[i];

    //DP with two variables:
    //prev2 = dp[i-2], prev1 = dp[i-1], cur = dp[i]
    int prev2 = 0;     //dp[-1] = 0 (before the first house)
    int prev1 = a[0];   //dp[0] = a[0] (best using first house or not)

    for (int i = 1; i < n; ++i) { //process houses 1..n-1
        int take = prev2 + a[i];  //rob current: add to dp[i-2]
        int skip = prev1;       //skip current: carry dp[i-1]
        int cur  = (take > skip) ? take : skip; //  best at i
        prev2 = prev1;       //advance dp window
        prev1 = cur;      //dp[i-1] becomes dp[i]
    }

    cout << prev1 << '\n';   //final answer = dp[n-1]

    delete[] a;                   
    return 0;                     
}
