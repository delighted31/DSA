/*You are given an array of integers. Your task is to perform Linear Search to find the index of the 
maximum element in the array. */
#include <stdio.h>

int main() {
    int n, i, maxIndex = 0;
    
    // Read array size
    scanf("%d", &n);

    int arr[n];

    // Read array elements
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Find the maximum element's index
    for (i = 1; i < n; i++) {
        if (arr[i] > arr[maxIndex]) {
            maxIndex = i; // Update max index
        }
    }

    // Print the index (convert to 1-based index)
    printf("Index of the maximum value: %d\n", maxIndex + 1);

    return 0;
}
