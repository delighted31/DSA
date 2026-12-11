#include<iostream>
#include<algorithm>
using namespace std;
long long maxMinPairSum(int *arr,int m){
    sort(arr,arr+m);
    long long sum=0;
    for(int i=0;i<m;i+=2){ //
        sum+=arr[i]; /*after sorting, each pair is 
                     (arr[i], arr[i+1]) min of that pair is arr[i], 
                      so just add arr[i]. */              
    }
    return sum;
}
int main(){
    int t;
    if(!(cin>>t)) return 0;
    while(t--){
        int m;
        cin>>m;
        int *nums=new int[m];
        for(int i=0;i<m;++i){
            cin>>nums[i];
        }
        long long ans=maxMinPairSum(nums,m);
        cout<<ans<<'\n';
        delete[] nums;
    }
    return 0; 
}
