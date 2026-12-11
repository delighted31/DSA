/* You are given an array of integers. Your task is to perform Insertion Sort and 
count the total number of shifts (i.e., the number of times elements are moved to make space 
for the current element). */
#include <stdio.h>
int main() {
    int n;
    scanf("%d", &n);

    int arr[n], i, j, key, shifts = 0;

    // Read array input
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Insertion Sort with Shift Count
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;

        // Move elements of arr[0..i-1] that are greater than key one position ahead
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j]; // Shift operation
            j--;
            shifts++; // Count the shift
        }
        arr[j + 1] = key;
    }

    // Print sorted array
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Print total shift count
    printf("%d\n", shifts);

    return 0;
}
