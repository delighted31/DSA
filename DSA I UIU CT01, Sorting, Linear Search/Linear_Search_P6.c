/*You are given an array of integers and an index. Your task is to use Linear Search to find the 
element at the specified index. */
#include <stdio.h>

int main() {
    int n, index;

    // Read array size
    scanf("%d", &n);

    int arr[n];

    // Read array elements
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Read the index to retrieve the element
    scanf("%d", &index);

    // Check if index is valid
    if (index >= 1 && index <= n) {
        printf("%d\n", arr[index - 1]); // Convert 1-based index to 0-based
    } else {
        printf("Invalid Index\n");
    }

    return 0;
}
