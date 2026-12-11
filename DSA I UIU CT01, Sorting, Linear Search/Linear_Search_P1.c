/*You are given an array of integers and a target value. Your task is to perform Linear Search to 
find the first occurrence of the target value in the array. */
#include <stdio.h>

int main() {
    int n, key, i, found = 0;
    
    // Read array size
    scanf("%d", &n);

    int arr[n];

    // Read array elements
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Read the key to search
    scanf("%d", &key);

    // Perform Linear Search
    for (i = 0; i < n; i++) {
        if (arr[i] == key) {
            printf("First Occurrence of the Key at the index: %d\n", i + 1);
            found = 1;
            break;
        }
    }

    // If key is not found
    if (!found) {
        printf("Not Found!\n");
    }

    return 0;
}
