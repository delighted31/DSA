/*You are given an array of integers. Your task is to use Linear Search to find the maximum 
even element in the array. If there are no even elements, print "No even number". */
#include <stdio.h>

int main() {
    int n, i, maxEven = -1, found = 0;

    // Read array size
    scanf("%d", &n);

    int arr[n];

    // Read array elements
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Find the maximum even element
    for (i = 0; i < n; i++) {
        if (arr[i] % 2 == 0) { // Check if even
            if (!found || arr[i] > maxEven) {
                maxEven = arr[i];
                found = 1;
            }
        }
    }

    // Output result
    if (found) {
        printf("Maximum even element: %d\n", maxEven);
    } else {
        printf("No even number\n");
    }

    return 0;
}
