#include<iostream>
#include<string>
using namespace std;
int* diStringMatch(string s,int &outLen){
    int n=(int)s.size();   // length of s, result size will be n+1
    int* perm=new int[n+1];
    int low=0;  // smallest unused number
    int high=n;   // largest  unused number
    for(int i=0;i<n;++i){
        if(s[i]=='I'){  // need perm[i] < perm[i+1]
            perm[i]=low;  // put smallest now
            ++low;  // shrink the range from the left
        }else{   // s[i] == 'D'  need perm[i] > perm[i+1]
            perm[i]=high;    // put largest now
            --high;   // shrink the range from the right
        }
    }
    perm[n]=low;   // one number remains (low == high)
    outLen=n+1;     // tell caller how many numbers we filled
    return perm;
}
int main(){
    int t;
    if(!(cin>>t)) return 0;
    while(t--){
        string s;
        cin>>s;
        int len=0;
        int* ans=diStringMatch(s,len);
        for(int i=0;i<len;++i){
            if(i) cout<<' ';
            cout<<ans[i];
        }
        cout<<'\n';
        delete[] ans;
    }
    return 0;
}
