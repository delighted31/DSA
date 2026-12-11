/*You are given an array of integers. Your task is to perform Linear Search to find the element 
that is closest to zero. If there are multiple elements with the same absolute value, return the 
one with the smallest index. */
#include <stdio.h>
#include <stdlib.h> // For abs()

int main() {
    int n, i, closest, minAbs;
    
    // Read array size
    scanf("%d", &n);

    int arr[n];

    // Read array elements
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Initialize closest element with first element
    closest = arr[0];
    minAbs = abs(arr[0]);

    // Find the element closest to zero
    for (i = 1; i < n; i++) {
        int absValue = abs(arr[i]);

        // Update closest if a smaller absolute value is found
        if (absValue < minAbs || (absValue == minAbs && arr[i] < closest)) {
            closest = arr[i];
            minAbs = absValue;
        }
    }

    // Print the result
    printf("Closest element to Zero: %d\n", closest);

    return 0;
}
