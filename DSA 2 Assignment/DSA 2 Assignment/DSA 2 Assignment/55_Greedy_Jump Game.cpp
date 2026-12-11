/*You are given an integer array nums. You are initially positioned at the array's first index, and each 
element in the array
 represents your maximum jump length at that position.

Return true if you can reach the last index, or false otherwise.

Example 1:

Input: nums = [2,3,1,1,4]
Output: true
Explanation: Jump 1 step from index 0 to 1, then 3 steps to the last index.
Example 2:

Input: nums = [3,2,1,0,4]
Output: false
Explanation: You will always arrive at index 3 no matter what. Its maximum jump length is 0, which makes
 it impossible to reach the last index.
 */


#include <iostream>   
using namespace std;   

//Returns true if we can reach last index.
bool canJump(int n, int* nums) {
    int lastGood = n - 1;       //end is trivially reachable from itself
    for (int i = n - 2; i >= 0; --i) {  //scan from right to left
        int far = i + nums[i];   //farthest we can jump from i
        if (far >= lastGood) {   //can we land on or beyond the current "good" index?
            lastGood = i;    //then i also becomes a "good" index
        }
    }
    return lastGood == 0;     //start must become "good"
}

int main() {
    int n;      //number of elements
    cin >> n;                            

    int* nums = new int[n];    //dynamic array 
    for (int i = 0; i < n; ++i) { //read the array
        cin >> nums[i];
    }

    bool ok = canJump(n, nums);  //run the DP
    cout << (ok ? "true" : "false") << '\n'; //print

    delete[] nums;                     
    return 0;                            
}
