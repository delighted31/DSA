// [01] Check if s is a subsequence of t: two-pointer scan
#include <iostream>               // [02] std::cin, std::cout
#include <string>                 // [03] std::string
using namespace std;              // [04] avoid std:: prefix below

// [05] Return true if s is a subsequence of t
bool isSubsequence(const string& s, const string& t) {
    int i = 0;                    // [06] pointer into s (next needed char)
    int j = 0;                    // [07] pointer into t (current scan pos)
    int n = (int)s.size();        // [08] length of s
    int m = (int)t.size();        // [09] length of t

    while (i < n && j < m) {      // [10] keep scanning while both have chars
        if (s[i] == t[j]) {       // [11] did we find the next needed char?
            ++i;                  // [12] yes → consume it from s
        }
        ++j;                      // [13] always advance in t
    }
    return i == n;                // [14] matched all of s?
}

int main() {
    ios::sync_with_stdio(false);  // [15] faster I/O
    cin.tie(nullptr);             // [16] no tie to cout

    int TC;                       // [17] number of test cases
    if (!(cin >> TC)) return 0;   // [18] exit if no valid integer
    while (TC--) {                // [19] loop over test cases
        string s, t;              // [20] input strings (no spaces)
        cin >> s >> t;            // [21] read s and t
        bool ok = isSubsequence(s, t);     // [22] run check
        cout << (ok ? "true" : "false")    // [23] print result
             << '\n';             // [24] newline for each case
    }
    return 0;                     // [25]
}
