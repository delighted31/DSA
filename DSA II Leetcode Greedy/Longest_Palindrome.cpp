//frequency-count greedy approach
#include<iostream>
#include<string>
using namespace std;
int longestPalindrome(string s){
    int freq[128]={0}; //counts for ascii
    for(char ch:s)   //iterating every characters of the string
        freq[(int)ch]++;  
    
    int length=0;
    bool odd=false;
    for(int c=0;c<128;++c){
        length+=(freq[c]/2)*2;
        if(freq[c]%2==1)
            odd=true;
        
    }
    if(odd){
        length+=1;
    }
        return length;
}
int main(){
    int t;
    if(!(cin>>t))
    return 0;  //if reading fails, exit
    while(t--){
        string s;
        cin>>s;
        cout<<longestPalindrome(s)<< '\n';
    }
    return 0;
}










