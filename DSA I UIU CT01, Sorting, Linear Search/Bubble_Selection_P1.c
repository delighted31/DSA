/*You are given an array of integers. Your task is to sort the array in ascending order 
using Bubble Sort, but with the following modifications: 
1. Skip Even Passes: You only perform sorting operations on odd-numbered passes (1st, 
3rd, 5th, etc.). The even-numbered passes (2nd, 4th, etc.) are skipped entirely. */
#include<stdio.h.>
int main(){
    int n;
    scanf("%d",&n);
    int arr[n];
    for(int i=0;i<n;i++){
        scanf("%d",&arr[i]);
    }
    int swapped, pass=0;
    for(int p=1;;p++){
        swapped=0;
        if(p%2==1){
            pass++;
            for(int i=0;i<n-1;i++){
                if(arr[i]>arr[i+1]){
                    int temp=arr[i];
                    arr[i]=arr[i+1];
                    arr[i+1]=temp;
                    swapped=1;
                }
            }
        if(!swapped){
            break;
        }
    }
    }
    for(int i=0;i<n;i++){
        printf("%d ",arr[i]);
    }
    printf("\n");
    printf("%d\n",pass);
}
