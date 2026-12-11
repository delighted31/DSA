/*Given an integer array nums, handle multiple queries of the following type:

Calculate the sum of the elements of nums between indices left and right inclusive where left <= right.
Implement the NumArray class:

NumArray(int[] nums) Initializes the object with the integer array nums.
int sumRange(int left, int right) Returns the sum of the elements of nums between indices left and right
 inclusive (i.e. nums[left] + nums[left + 1] + ... + nums[right]).
 
Example 1:

Input
["NumArray", "sumRange", "sumRange", "sumRange"]
[[[-2, 0, 3, -5, 2, -1]], [0, 2], [2, 5], [0, 5]]
Output
[null, 1, -1, -3]

Explanation
NumArray numArray = new NumArray([-2, 0, 3, -5, 2, -1]);
numArray.sumRange(0, 2); // return (-2) + 0 + 3 = 1
numArray.sumRange(2, 5); // return 3 + (-5) + 2 + (-1) = -1
numArray.sumRange(0, 5); // return (-2) + 0 + 3 + (-5) + 2 + (-1) = -3
*/



#include <iostream>     
using namespace std;   
const int MAXN = 200000;  
int nums[MAXN];            //  original numbers
int dp[MAXN + 1];          //  prefix sums: dp[i] = sum of nums[0..i-1]


int main() {
    int n;                         //  number of elements
    cin >> n;                      //  read n
    // [14] read the array
    for (int i = 0; i < n; ++i) {  //  loop over all indices
        cin >> nums[i];            //  read nums[i]
    }

    // [17] build prefix DP
    dp[0] = 0;                     //  base: empty prefix has sum 0
    for (int i = 1; i <= n; ++i) { //  fill dp[1..n]
        dp[i] = dp[i - 1] + nums[i - 1]; //  recurrence: add current element
    }

    int q;                         //  number of queries
    cin >> q;                   
    while (q--) {                  //  answer each query
        int L, R;                  //  0-based inclusive range
        cin >> L >> R;        
        //  assume 0 <= L <= R < n. If needed, add checks here.
        int ans = dp[R + 1] - dp[L]; //  O(1) range sum via prefix DP
        cout << ans << '\n';       
    }

    return 0;                     
}
