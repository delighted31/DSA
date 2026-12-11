/*You are given an array of integers. Your task is to perform Insertion Sort and find 
the element that moves the most (i.e., the element that is shifted the greatest number of times 
during the sorting process). */
#include <stdio.h>
int main() {
    int n;
    scanf("%d", &n);

    int arr[n], moves[n], i, j, key;

    // Read array input and initialize move count
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
        moves[i] = 0; // Initialize move count for each element
    }

    // Perform Insertion Sort and count movements
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        int count = 0; // Count movements for this key

        // Shift elements greater than key
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            moves[j + 1]++; // Increment move count for shifted element
            j--;
            count++;
        }
        arr[j + 1] = key;
        moves[j + 1] = count; // Store moves for the inserted element
    }

    // Find the element with the most movements
    int max_moves = 0, min_element = 1001; // Use 1001 (out of range) as placeholder
    for (i = 0; i < n; i++) {
        if (moves[i] > max_moves) {
            max_moves = moves[i];
            min_element = arr[i];
        } else if (moves[i] == max_moves && arr[i] < min_element) {
            min_element = arr[i]; // Choose the smallest element in case of a tie
        }
    }

    // Print sorted array
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Print the most moved element and its count
    printf("%d moved %d times\n", min_element, max_moves);

    return 0;
}
