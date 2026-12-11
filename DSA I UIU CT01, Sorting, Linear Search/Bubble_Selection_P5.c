/* You are given an array of integers. Your task is to perform the last swap in both 
Bubble Sort and Selection Sort and then print the modified array. */
#include <stdio.h>
int main() {
    int n;
    scanf("%d", &n);
    int arr_bubble[n], arr_selection[n];
    
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr_bubble[i]);
        arr_selection[i] = arr_bubble[i]; // Copy the array for Selection Sort
    }
    // Bubble Sort to find the last swap
    int last_swap_i_bubble = -1, last_swap_j_bubble = -1;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr_bubble[j] > arr_bubble[j + 1]) {
                // Perform the swap
                int temp = arr_bubble[j];
                arr_bubble[j] = arr_bubble[j + 1];
                arr_bubble[j + 1] = temp;
                // Record the indices of the last swap
                last_swap_i_bubble = j;
                last_swap_j_bubble = j + 1;
            }
        }
    }
    // Print the modified array after the last swap in Bubble Sort
    printf("After Bubble Sort:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr_bubble[i]);
    }
    printf("\n");
    // Selection Sort to find the last swap
    int last_swap_i_selection = -1, last_swap_j_selection = -1;
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr_selection[j] < arr_selection[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            // Perform the swap
            int temp = arr_selection[i];
            arr_selection[i] = arr_selection[min_idx];
            arr_selection[min_idx] = temp;
            // Record the indices of the last swap
            last_swap_i_selection = i;
            last_swap_j_selection = min_idx;
        }
    }
    // Print the modified array after the last swap in Selection Sort
    printf("After Selection Sort:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr_selection[i]);
    }
    printf("\n");
    
    return 0;
}