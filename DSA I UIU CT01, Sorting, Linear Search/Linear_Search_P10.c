/*You are given an array of integers. Your task is to perform Linear Search to find the first 
negative number in the array. If no negative number is found, print "No negative number". */
#include <stdio.h>

int main() {
    int n, i;

    // Read array size
    scanf("%d", &n);

    int arr[n];

    // Read array elements
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Find the first negative number
    for (i = 0; i < n; i++) {
        if (arr[i] < 0) {
            printf("%d\n", arr[i]);
            return 0; // Stop as soon as we find the first negative number
        }
    }

    // If no negative number is found
    printf("No negative number\n");

    return 0;
}
