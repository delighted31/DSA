#include<iostream>
using namespace std;
int main(){
    int n;
    cin>>n;
    int A[n];
    for(int i=0;i<n;i++){
        cin>>A[i];
    }
    for(int i=0;i<n-1;i++){
        //int minVal=A[i];
        int minIdx=i;
        for(int j=i+1;j<n;j++){
            if(A[j]<A[minIdx]){
               // minVal=A[j];
                minIdx=j;
        }
        }
        int temp=A[i];
        A[i]=A[minIdx];
        A[minIdx]=temp;
        

    }
    for(int i=0;i<n;i++){
        cout<<A[i]<<" ";
    }
}