/*You are given an array of integers. Your task is to check if the array is already 
sorted or if it can be sorted by swapping only one pair of elements. You can use either 
Bubble Sort or Selection Sort to determine this. */
#include <stdio.h>
int main() {
    int n;
    scanf("%d", &n);
    int arr[n], i, j;
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    // Step 1: Check if the array is already sorted
    int sorted = 1;
    for (i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            sorted = 0;
            break;
        }
    }
    if (sorted) {
        printf("Already Sorted\n");
        return 0;
    }
    // Step 2: Try swapping each pair and check if the array becomes sorted
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            // Swap arr[i] and arr[j]
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;

            // Check if sorted
            int is_sorted = 1;
            for (int k = 0; k < n - 1; k++) {
                if (arr[k] > arr[k + 1]) {
                    is_sorted = 0;
                    break;
                }
            }

            // Undo the swap
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;

            if (is_sorted) {
                printf("One Swap Needed\n");
                return 0;
            }
        }
    }

    // Step 3: If no single swap fixes the array, print "More Than One Swap Needed"
    printf("More Than One Swap Needed\n");

    return 0;
}
