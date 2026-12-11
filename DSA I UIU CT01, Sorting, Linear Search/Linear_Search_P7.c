/*You are given an array of integers. Your task is to perform Linear Search to check if the array is 
sorted in ascending order. */
#include <stdio.h>

int main() {
    int n, i, sorted = 1;

    // Read array size
    scanf("%d", &n);

    int arr[n];

    // Read array elements
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Check if the array is sorted
    for (i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            sorted = 0; // Not sorted
            break;
        }
    }

    // Output result
    if (sorted) {
        printf("Sorted\n");
    } else {
        printf("Not Sorted\n");
    }

    return 0;
}
