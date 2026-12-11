/*There are some spherical balloons taped onto a flat wall that represents the XY-plane. The balloons 
are represented as a 2D integer array points where points[i] = [xstart, xend] denotes a balloon whose 
horizontal diameter stretches between xstart and xend. You do not know the exact y-coordinates of the balloons.

Arrows can be shot up directly vertically (in the positive y-direction) from different points along 
the x-axis. A balloon with xstart and xend is burst by an arrow shot at x if xstart <= x <= xend.
 There is no limit to the number of arrows that can be shot. A shot arrow keeps traveling up 
 infinitely, bursting any balloons in its path.

Given the array points, return the minimum number of arrows that must be shot to burst all balloons.

Example 1:

Input: points = [[10,16],[2,8],[1,6],[7,12]]
Output: 2
Explanation: The balloons can be burst by 2 arrows:
- Shoot an arrow at x = 6, bursting the balloons [2,8] and [1,6].
- Shoot an arrow at x = 11, bursting the balloons [10,16] and [7,12].
Example 2:

Input: points = [[1,2],[3,4],[5,6],[7,8]]
Output: 4
Explanation: One arrow needs to be shot for each balloon for a total of 4 arrows.
Example 3:

Input: points = [[1,2],[2,3],[3,4],[4,5]]
Output: 2
Explanation: The balloons can be burst by 2 arrows:
- Shoot an arrow at x = 2, bursting the balloons [1,2] and [2,3].
- Shoot an arrow at x = 4, bursting the balloons [3,4] and [4,5].
*/


#include <iostream>    
#include <algorithm>   
using namespace std;    

//  Interval type to store a balloon's [start, end]
struct Balloon {
    int s;  // start
    int e;  // end
};

// Comparator: sort balloons by end ascending, tie by start
bool byEnd(const Balloon& a, const Balloon& b) {
    if (a.e != b.e) return a.e < b.e;
    return a.s < b.s;
}

int main() {
    int n;                        //  number of balloons
    if (!(cin >> n)) return 0;    //  read n; exit if input fails
    if (n <= 0) {                 //  no balloons → no arrows
        cout << 0 << '\n';
        return 0;
    }

    Balloon* a = new Balloon[n];  //  array of balloons 
    for (int i = 0; i < n; ++i) { //  read each [start, end]
        cin >> a[i].s >> a[i].e;
    }

    sort(a, a + n, byEnd);        //  sort by end to enable DP/binary search

    int* ends = new int[n];       //  ends[i] = a[i].e (for binary search)
    for (int i = 0; i < n; ++i) ends[i] = a[i].e;

    int* dp = new int[n];         //  dp[i] = min arrows for balloons 0..i
    dp[0] = 1;                    //  first interval needs one arrow

    for (int i = 1; i < n; ++i) {                 //  fill dp[1..n-1]
        int lo = 0, hi = i - 1, t = -1;          //  find last end < a[i].s
        while (lo <= hi) {                        //  binary search on ends
            int mid = (lo + hi) / 2;            
            if (ends[mid] < a[i].s) {             //  non-overlapping
                t = mid;                          //  candidate boundary
                lo = mid + 1;                     //  search to the right
            } else {
                hi = mid - 1;                     //  move left
            }
        }
        int useArrow = 1 + (t >= 0 ? dp[t] : 0);  //  shoot at end[i]
        int skip     = dp[i - 1];                 //  or rely on previous plan
        dp[i] = (useArrow < skip) ? useArrow : skip; //  take minimum
    }

    cout << dp[n - 1] << '\n';    //  print final answer

    delete[] a;                  
    delete[] ends;             
    delete[] dp;              
    return 0;                   
}
