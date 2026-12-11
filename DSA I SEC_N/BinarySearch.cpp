#include <iostream>
using namespace std;
int main(){
    int n,t;
    cout<<"Enter array size: ";
    cin>>n;
    int a[1000];
    cout<<"Enter array elements: ";
    for(int i=0;i<n;i++){
        cin>>a[i];
    }
    cout<<"Enter target value: ";
    cin>>t;
    int low,high,mid;
    int first=-1;
    int last=-1;
    low=0;
    high=n-1;
    while(low<=high){
        mid=(low+high)/2;
        if(a[mid]==t){
            first=mid;
            high=mid-1;
        }else if(a[mid]<t){
            high=mid-1;
        }else{
            low=mid+1;
        }
    }
    low=0;
    high=n-1;
    while(low<=high){
        mid=(low+high)/2;
        if(a[mid]==t){
            last=mid;
            low=mid+1;
        }else if(a[mid]<t){
            high=mid-1;
        }else{
            low=mid+1;
        }
    }
    if(first==-1|| last==-1){
        cout<<"[-1,-1]"<<endl;
    }else{
        cout<<"["<<first<<","<<last<<"]"<<endl;
    }
}
