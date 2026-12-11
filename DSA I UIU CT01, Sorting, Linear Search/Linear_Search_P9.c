/*You are given an array of integers. Your task is to perform Linear Search to check if the array 
contains only positive numbers. */
#include <stdio.h>

int main() {
    int n, i, allPositive = 1;

    // Read array size
    scanf("%d", &n);

    int arr[n];

    // Read array elements
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Check for any negative number
    for (i = 0; i < n; i++) {
        if (arr[i] < 0) {
            allPositive = 0; // Found a negative number
            break;
        }
    }

    // Output result
    if (allPositive) {
        printf("All Positive\n");
    } else {
        printf("Contains Negative\n");
    }

    return 0;
}
