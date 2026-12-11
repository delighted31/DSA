// greedy+two pointers after sorting
#include<iostream>  //cin,cout
#include <algorithm> //sort
using namespace std;
int main(){
    int t;
    if(!(cin>>t)) return 0;
    while(t--){
        int n;
        cin>>n;
        int* g=new int[n];  //dynamic array for greed factors
        for(int i=0;i<n;++i){
            cin>>g[i];
        }
        int m;
        cin>>m;
        int* s=new int[m];  //dynamic array for cookie sizes
        for(int j=0;j<m;++j){
            cin>>s[j];
        }
        sort(g,g+n);
        sort(s,s+m);
         
         int i=0; //child index(least greedy->most)
         int j=0; //cookie index(smallest->largest)
         int content=0;
         while(i<n && j<m){
            if(s[j]>=g[i]){
                ++content; //one more happy child
                ++i; //next child
                ++j; //next cookie
            }else{
                ++j;  //cookie too small->try a bigger one
            }
         }
         cout<<content<<'\n';
         delete[] g;
         delete[] s;
    }
    return 0;
}

