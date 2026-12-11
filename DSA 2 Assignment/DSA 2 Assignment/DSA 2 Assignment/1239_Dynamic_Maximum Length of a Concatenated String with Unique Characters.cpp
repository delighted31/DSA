/*You are given an array of strings arr. A string s is formed by the concatenation of a subsequence of arr
 that has unique characters.
Return the maximum possible length of s.
A subsequence is an array that can be derived from another array by deleting some or no elements
 without changing the order of the remaining elements.

Example 1:

Input: arr = ["un","iq","ue"]
Output: 4
Explanation: All the valid concatenations are:
- ""
- "un"
- "iq"
- "ue"
- "uniq" ("un" + "iq")
- "ique" ("iq" + "ue")
Maximum length is 4.

Example 2:

Input: arr = ["cha","r","act","ers"]
Output: 6
Explanation: Possible longest valid concatenations are "chaers" ("cha" + "ers") and "acters" ("act" + "ers").

Example 3:

Input: arr = ["abcdefghijklmnopqrstuvwxyz"]
Output: 26
Explanation: The only string in arr has all 26 characters.
*/


#include <iostream>    
#include <string>       
using namespace std;   
int makeMaskAndCheck(const string& s, int& len) {
    int mask = 0;    //26-bit set for letters seen
    for (int i = 0; i < (int)s.size(); ++i) {
        char c = s[i];    //current character
        if (c < 'a' || c > 'z')   //only lowercase allowed by problem statement
            return -1;    //treat anything else as invalid
        int bit = c - 'a';    //map 'a'..'z' -> 0..25
        if (mask & (1 << bit))   //duplicate letter inside the word -> invalid
            return -1;
        mask |= (1 << bit);  //set this letter's bit
    }
    len = (int)s.size();  //return the word length alongside
    return mask;  //valid mask
}

int main() {
    int n;    //number of input words
    if (!(cin >> n))
     return 0;     

    //Read words; keep only those with all-unique letters
    const int MAXN = 20;  //LC limit is ≤16
    string words[MAXN];   //raw words (not strictly needed)
    for (int i = 0; i < n; ++i) 
    cin >> words[i];

    int masks[MAXN];    //bitmask per valid word
    int lens[MAXN];   //length per valid word
    int k = 0;   //count of valid words kept

    for (int i = 0; i < n; ++i) {
        int len = 0;   //temp length holder
        int m = makeMaskAndCheck(words[i], len); //build mask or -1
        if (m != -1) {    //keep only valid (all letters unique)
            masks[k] = m;           
            lens[k]  = len;      
            ++k;                  
        }
    }

    //DP over masks: states[] stores all reachable masks so far,
    //slen[] stores the concatenated length for that mask.
    const int CAP = (1 << 16) + 5;  //up to 65,536 states (k ≤ 16)
    static int states[CAP];  //reachable masks
    static int slen[CAP];  //their lengths
    int sc = 1;     //current count of states
    states[0] = 0;  //empty set of letters
    slen[0] = 0;   //length 0

    int best = 0;  //answer

    for (int i = 0; i < k; ++i) {    //try to add word i
        int base = sc;   //snapshot of current states
        for (int t = 0; t < base; ++t) {   //iterate existing masks only
            if ((states[t] & masks[i]) == 0) {  //no letter conflict?
                int nm = states[t] | masks[i];  //new combined mask
                int nl = slen[t] + lens[i];   //new length
                states[sc] = nm;    //append new state
                slen[sc] = nl;                 
                if (nl > best) best = nl;   //keep the maximum
                ++sc;    //grow states
            }
        }
    }

    cout << best << '\n';   //print maximum length
    return 0;                        
}
