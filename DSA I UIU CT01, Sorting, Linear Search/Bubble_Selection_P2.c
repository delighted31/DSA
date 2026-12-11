/*You are given an array of integers. Your task is to sort the array in ascending order 
using both Bubble Sort and Selection Sort, but with the following modifications: 
1. Early Stopping Condition: If a pass does not perform any swaps (in Bubble Sort) or if 
no new minimum is found (in Selection Sort), the algorithm should stop immediately, 
even if the next pass would have been executed. */
#include<stdio.h>
int main(){
    int n;
    scanf("%d",&n);
    int arr[n];
    for(int i=0;i<n;i++){
        scanf("%d",&arr[i]);

    }
    int passes=0;
    int swapped;
    for(int i=0;i<n-1;i++){
        swapped=0; // reset swap
        passes++;
        for(int j=0;j<n-1-i;j++){
            if(arr[j]>arr[j+1]){
                int temp=arr[j];
                arr[j]=arr[j+1];
                arr[j+1]=temp;
                swapped=1;  //a swap occured
            }
        }
        if(!swapped){
            break;
        }
    }
    if(swapped){
        for(int i=0;i<n-1;i++){
            int minIdx=i;
            int no_swap=1;  //assume no new min is found
            passes++;
            for(int j=i+1;j<n;j++){
                if(arr[j]<arr[minIdx]){
                    minIdx=j;
                    no_swap=0; //a new min was found
                }
            }
            if(minIdx!=i){
                int temp=arr[i];
                arr[i]=arr[minIdx];
                arr[minIdx]=temp;
            }
            if(no_swap){
                break;
            }
        }
    }
    for(int i=0;i<n;i++){
        printf("%d ",arr[i]);
    }
    printf("\n");
    printf("%d\n",passes);
}