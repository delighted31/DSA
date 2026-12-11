#include<stdio.h>
int main(){
    int n;
    scanf("%d",&n);
    int arr[n];
    for(int i=0;i<n;i++){
        scanf("%d",&arr[i]);
    }
    int target;
    printf("Enter the nmuber to search: ");
    scanf("%d",&target);
    int found=0;
    for(int i=0;i<n;i++){
        if(arr[i]==target){
            printf("Element found at index %d\n",i);
            found=1;
            break;
        }
    }
    if(!found){
        printf("Element not in the array\n");
    }
}