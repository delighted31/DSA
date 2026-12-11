/*You are given an array of integers. Your task is to perform Insertion Sort, but this 
time, you need to find out how many elements do not move (i.e., elements that are already in 
their correct positions during the sorting process). */
#include <stdio.h>
int main() {
    int n;
    scanf("%d", &n);

    int arr[n], sorted[n], i, j, key, no_move = 0;

    // Read array input
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
        sorted[i] = arr[i]; // Copy the original array for comparison later
    }

    // Perform Insertion Sort
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;

        // Shift elements that are greater than key
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }

    // Count elements that did not move
    for (i = 0; i < n; i++) {
        if (arr[i] == sorted[i]) {
            no_move++;
        }
    }

    // Print sorted array
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Print count of elements that did not move
    printf("%d\n", no_move);

    return 0;
}
