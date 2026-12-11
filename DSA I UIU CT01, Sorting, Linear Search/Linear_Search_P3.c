/*You are given an array of integers and a target value. Your task is to perform Linear Search to 
find how many times the target value occurs in the array. */
#include <stdio.h>

int main() {
    int n, key, i, count = 0;
    
    // Read array size
    scanf("%d", &n);

    int arr[n];

    // Read array elements
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Read the key to search
    scanf("%d", &key);

    // Perform Linear Search and count occurrences
    for (i = 0; i < n; i++) {
        if (arr[i] == key) {
            count++;
        }
    }

    // Output the result
    printf("The target value occurs %d time(s)\n", count);

    return 0;
}
