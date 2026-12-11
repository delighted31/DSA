#include<iostream>
#include<string>
using namespace std;
bool isPalindromeRange(string s,int l,int r){
        while(l<r){
            if(s[l]!=s[r]) return false; //any mismatch=>not a palindrome
            ++l; //move both pointers inward
            --r;  //move both pointers inward
        }
        return true;  //finished without mismatches
    }
    bool validPalindromeOneDelete(string s){
        int i=0;
        int j=(int)s.size()-1;  //j=n-1
        while(i<j && s[i]==s[j]){
            ++i;
            --j;
        }
        if(i>=j) return true; //all pairs matched=>already a palindrome
         // First mismatch at (i, j):
    // Option 1: delete s[i] and test s[i+1..j]
    // Option 2: delete s[j] and test s[i..j-1]
    // If either range is a palindrome, we can fix it with one deletion
        return isPalindromeRange(s,i+1,j) || isPalindromeRange(s,i,j-1);
    }
    int main(){
        int t;
        if(!(cin>>t)) return 0;
        while(t--){
            string s;
            cin>>s;
            bool ok=validPalindromeOneDelete(s);
            cout<<(ok ? "true" : "false")<<'\n';
        }
        return 0;
    }
