/*Given a string s, rearrange the characters of s so that any two adjacent characters are not the same.

Return any possible rearrangement of s or return "" if not possible.

Example 1:
Input: s = "aab"
Output: "aba"

Example 2:
Input: s = "aaab"
Output: ""
*/


#include <iostream>     
#include <string>       
using namespace std;    
int main() {
    string s;       
    if (!(cin >> s))
     return 0;    

    int n = (int)s.size();   //length
    if (n <= 1) {      //length 0/1 is already valid
        cout << s << '\n';
        return 0;
    }

    int cnt[26];    //frequency of 'a'..'z'
    for (int i = 0; i < 26; ++i) cnt[i] = 0;  //zero init
    for (int i = 0; i < n; ++i) {  //count letters
        char c = s[i];
        if (c < 'a' || c > 'z') {  //safety:expect lowercase
            cout << "" << '\n';
            return 0;
        }
        cnt[c - 'a']++;
    }

    int maxIdx = 0;  //index of most frequent char
    for (int i = 1; i < 26; ++i)    //find max
        if (cnt[i] > cnt[maxIdx]) 
        maxIdx = i;

    if (cnt[maxIdx] > (n + 1) / 2) {   //feasibility check
        cout << "" << '\n';
        return 0;
    }

    string ans(n, ' ');   //result buffer
    int pos = 0;      //start filling even positions

    while (cnt[maxIdx] > 0) {     //place all of the max char at 0,2,4,...
        ans[pos] = char('a' + maxIdx);        
        pos += 2;     //jump to next even slot
        cnt[maxIdx]--;                         
    }

    for (int ch = 0; ch < 26; ++ch) {    // place remaining letters
        while (cnt[ch] > 0) {
            if (pos >= n) 
            pos = 1;   //once evens are filled, switch to odd indices
            ans[pos] = char('a' + ch);           
            pos += 2;                            
            cnt[ch]--;                         
        }
    }

    cout << ans << '\n';  
    return 0;                                    
}
