/*You have intercepted a secret message encoded as a string of numbers. The message is decoded via 
the following mapping:

"1" -> 'A'

"2" -> 'B'

...

"25" -> 'Y'

"26" -> 'Z'

However, while decoding the message, you realize that there are many different ways you can decode the 
message because some codes are contained in other codes ("2" and "5" vs "25").

For example, "11106" can be decoded into:

"AAJF" with the grouping (1, 1, 10, 6)
"KJF" with the grouping (11, 10, 6)
The grouping (1, 11, 06) is invalid because "06" is not a valid code (only "6" is valid).
Note: there may be strings that are impossible to decode.

Given a string s containing only digits, return the number of ways to decode it. If the entire 
string cannot be decoded in any valid way, return 0.

The test cases are generated so that the answer fits in a 32-bit integer.
*/


#include <iostream>      
#include <string>        
using namespace std;     

int numDecodings(const string& s) {
    int n = (int)s.size();  //length of the input string
    if (n == 0) 
    return 0;   //empty: no decodings 

    int* dp = new int[n + 1];  //dp[0..n]
    dp[0] = 1;     //base: empty prefix
    dp[1] = (s[0] != '0') ? 1 : 0;   //first char cannot be '0'  

    for (int i = 2; i <= n; ++i) {   //fill dp[2..n]
        dp[i] = 0;     //start with zero ways

        char c1 = s[i - 1];  //last char of current prefix
        char c0 = s[i - 2];  //second last char

        if (c1 != '0') {   //single digit valid if not '0'
            dp[i] += dp[i - 1];   //use s[i-1] alone
        }

        if (c0 == '1' || (c0 == '2' && c1 <= '6')) { //valid two-digit 10..26
            dp[i] += dp[i - 2];   //use s[i-2..i-1] together
        }
    }

    int ans = dp[n];    //total ways for full string
    delete[] dp;                         
    return ans;                        
}

int main() {
    string s;    //input string of digits
    cin >> s;     //read from console

    int ways = numDecodings(s);   //compute DP
    cout << ways << '\n';                     

    return 0;                               
}
