#include<stdio.h>
int main(){
    int n;
    scanf("%d",&n);
    int arr[n];
    for(int i=0;i<n;i++){
        scanf("%d",&arr[i]);
    }
    for(int i=0;i<n;i++){
        for(int j=1;j<n;j++){
            int t=arr[j];
            int i=j-1;
            while(i>=0 && arr[i]<t){
                arr[i+1]=arr[i];
                i--;
            }
            arr[i+1]=t;
        }
    }
    for(int i=0;i<n;i++){
        printf("%d ",arr[i]);
    }
}