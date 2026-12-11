/*You are given an array of integers. Your task is to sort the array in ascending 
order using Bubble Sort and Selection Sort and count the total number of swaps 
performed during the sorting process. */
#include <stdio.h>
int main() {
    int n;
    scanf("%d", &n);
    int arr[n], i, j, swaps = 0;
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    int swapped;
    for (i = 0; i < n - 1; i++) {
        swapped = 0;  
        for (j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
                swaps++;
            }
        }
        if (!swapped) {
            break;
        }
    }
    if (swapped) {
        for (i = 0; i < n - 1; i++) {
            int min_index = i;
            for (j = i + 1; j < n; j++) {
                if (arr[j] < arr[min_index]) {
                    min_index = j;
                }
            }
            if (min_index != i) {
                int temp = arr[i];
                arr[i] = arr[min_index];
                arr[min_index] = temp;
                swaps++;
            }
        }
    }

    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    printf("%d\n", swaps);

    return 0;
}
