/*Given a string s and a dictionary of strings wordDict, return true if s can be segmented into a 
space-separated sequence of one or more dictionary words.

Note that the same word in the dictionary may be reused multiple times in the segmentation.

Example 1:

Input: s = "leetcode", wordDict = ["leet","code"]
Output: true
Explanation: Return true because "leetcode" can be segmented as "leet code".
Example 2:

Input: s = "applepenapple", wordDict = ["apple","pen"]
Output: true
Explanation: Return true because "applepenapple" can be segmented as "apple pen apple".
Note that you are allowed to reuse a dictionary word.
Example 3:

Input: s = "catsandog", wordDict = ["cats","dog","sand","and","cat"]
Output: false
*/


#include <iostream>              
#include <string>              
#include <unordered_set>         //  hash set for fast word lookup
using namespace std;           

int main() {
    string s;                    //  the input string to segment
    int m;                       //  number of dictionary words
    if (!(cin >> s >> m)) return 0; //  read s and m; exit if input fails

    unordered_set<string> dict;  //  dictionary for O(1) average lookup
    dict.reserve(m * 2);         // reserve buckets to reduce rehashes

    int maxLen = 0;              //  longest word length (for pruning)
    for (int i = 0; i < m; ++i) { //  read m words
        string w;                //  temp holder
        cin >> w;                //  read word
        dict.insert(w);          //  add to dictionary
        int L = (int)w.size();   //  compute length
        if (L > maxLen) maxLen = L; //  track maximum
    }

    int n = (int)s.size();       //  length of input string
    bool* dp = new bool[n + 1];  //  dp[i] = can segment first i chars
    dp[0] = true;                //  empty prefix is segmentable

    for (int i = 1; i <= n; ++i) {         //  fill dp[1..n]
        dp[i] = false;                      //  default: not segmentable
        int start = i - maxLen;             //  only need to check last maxLen chars
        if (start < 0) start = 0;           //  clamp to 0

        for (int j = i - 1; j >= start; --j) { //  try split at j
            if (!dp[j]) continue;               //  left part must be valid
            string piece = s.substr(j, i - j);  //  right part candidate
            if (dict.find(piece) != dict.end()) { //  found in dictionary?
                dp[i] = true;                   //  then prefix i is segmentable
                break;                          //  no need to search further
            }
        }
    }

    cout << (dp[n] ? "true" : "false") << '\n'; //  print answer

    delete[] dp;                 
    return 0;                       
}
