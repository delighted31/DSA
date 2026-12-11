/*You are a professional robber planning to rob houses along a street. Each house has a certain
 amount of money stashed. All houses at this place are arranged in a circle. That means the first
  house is the neighbor of the last one. Meanwhile, adjacent houses have a security system
   connected, and it will automatically contact the police if two adjacent houses were broken into on the same night.

Given an integer array nums representing the amount of money of each house, return the maximum
 amount of money you can rob tonight without alerting the police.

Example 1:

Input: nums = [2,3,2]
Output: 3
Explanation: You cannot rob house 1 (money = 2) and then rob house 3 (money = 2), because they are adjacent houses.
Example 2:

Input: nums = [1,2,3,1]
Output: 4
Explanation: Rob house 1 (money = 1) and then rob house 3 (money = 3).
Total amount you can rob = 1 + 3 = 4.
Example 3:

Input: nums = [1,2,3]
Output: 3
*/


#include <iostream>          
using namespace std;           

int robLinear(int* a, int l, int r) {
    if (l > r) return 0;    //empty segment
    int prev2 = 0;      //dp[i-2]
    int prev1 = a[l];   //dp[i-1] after first element
    for (int i = l + 1; i <= r; ++i) {  //scan remaining
        int take = prev2 + a[i];  //rob current
        int skip = prev1;    //skip current
        int cur  = (take > skip) ? take : skip;  //best here
        prev2 = prev1;   //advance window
        prev1 = cur;                  
    }
    return prev1;   //best over l..r
}

int main() {
    int n;        //number of houses (circle)
    if (!(cin >> n))
     return 0;           
    if (n <= 0) {   //nothing to rob
        cout << 0 << '\n';
        return 0;
    }

    int* a = new int[n];               
    for (int i = 0; i < n; ++i) 
    cin >> a[i]; //read amounts

    if (n == 1) {    //single house
        cout << a[0] << '\n';
        delete[] a;
        return 0;
    }

    int case1 = robLinear(a, 0, n - 2);  //exclude last
    int case2 = robLinear(a, 1, n - 1);  //exclude first
    int ans = (case1 > case2) ? case1 : case2; //choose better

    cout << ans << '\n';               

    delete[] a;                         
    return 0;                         
}
