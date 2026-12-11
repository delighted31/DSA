/*You are given an array of integers. Your task is to perform Insertion Sort and 
count the total number of comparisons made while sorting the array. */
#include <stdio.h>
int main() {
    int n;
    scanf("%d", &n);

    int arr[n], i, j, key, comparisons = 0;

    // Read array input
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Perform Insertion Sort and count comparisons
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;

        // Compare and shift elements if needed
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];  // Shift element
            j--;
            comparisons++;  // Count the comparison
        }

        // One last comparison is made where arr[j] is not greater than key
        if (j >= 0) {
            comparisons++;
        }

        arr[j + 1] = key;
    }

    // Print sorted array
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Print total comparisons made
    printf("%d\n", comparisons);

    return 0;
}
