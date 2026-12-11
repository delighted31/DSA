/*This variation of Bubble Sort sorts an array in descending order, but with a 
unique swap mechanism: 
1. A swap between two elements is only allowed if the sum of the two elements is even. 
If the sum is odd, the swap is skipped. The sorting process follows the usual Bubble Sort 
logic, but swaps are conditionally executed based on the sum. */
#include <stdio.h>
int main() {
    int n;
    scanf("%d", &n);
    int arr[n], i, j, swaps = 0;
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    for (i = 0; i < n - 1; i++) {
        int swapped = 0;  // Track if swaps happen in this pass

        for (j = 0; j < n - 1 - i; j++) {
            if (arr[j] < arr[j + 1] && (arr[j] + arr[j + 1]) % 2 == 0) {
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

    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("%d\n", swaps);

    return 0;
}
