/*You are given an array of integers and a target value. Your task is to perform Linear Search to 
find the last occurrence of the target value in the array.*/
#include <stdio.h>

int main() {
    int n, key, i, lastIndex = -1;
    
    // Read array size
    scanf("%d", &n);

    int arr[n];

    // Read array elements
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Read the key to search
    scanf("%d", &key);

    // Perform Linear Search to find the last occurrence
    for (i = 0; i < n; i++) {
        if (arr[i] == key) {
            lastIndex = i; // Store 0-based index of the last occurrence
        }
    }

    // Output the result
    if (lastIndex != -1) {
        printf("Last Occurrence of the Key at the index: %d\n", lastIndex + 1); // Convert to 1-based index
    } else {
        printf("Not Found!\n");
    }

    return 0;
}
