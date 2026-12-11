/*You are given an array of integers. Your task is to perform Insertion Sort, but 
instead of focusing on the sorting process, you need to count the number of elements that are 
already in sorted order when the algorithm starts (i.e., the elements that do not need to be 
moved during the sorting process). */
#include <stdio.h>
int main() {
    int n;
    scanf("%d", &n);

    int arr[n], sorted[n], i, j, key, sorted_count = 0;

    // Read array input
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
        sorted[i] = arr[i]; // Copy the original array
    }

    // Sort the copied array to determine correct positions
    for (i = 1; i < n; i++) {
        key = sorted[i];
        j = i - 1;
        while (j >= 0 && sorted[j] > key) {
            sorted[j + 1] = sorted[j];
            j--;
        }
        sorted[j + 1] = key;
    }

    // Count elements that are already in their correct position
    for (i = 0; i < n; i++) {
        if (arr[i] == sorted[i]) {
            sorted_count++;
        }
    }

    // Print sorted array
    for (i = 0; i < n; i++) {
        printf("%d ", sorted[i]);
    }
    printf("\n");

    // Print count of elements already in correct position
    printf("%d\n", sorted_count);

    return 0;
}
