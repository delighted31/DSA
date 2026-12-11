#include <iostream>   // for cin, cout
#include <algorithm>  // for sort
using namespace std;

// Return the largest perimeter or 0 if impossible.
// arr points to the numbers; n is the number of elements.
int largestPerimeter(int *arr, int n) {
    // 1) Sort ascending so that for i<i+1<i+2 we have arr[i] <= arr[i+1] <= arr[i+2]
    sort(arr, arr + n);

    // 2) Start from the largest triple and move left
    for (int i = n - 3; i >= 0; --i) {
        // Grab the current three sides
        long long a = arr[i];       // smallest of the triple
        long long b = arr[i + 1];
        long long c = arr[i + 2];   // largest of the triple

        // Triangle condition for sorted sides: a + b > c
        if (a + b > c) {
            // First valid triple from the right gives the maximum perimeter
            return (int)(a + b + c);
        }
        // Otherwise this c is too large to pair with any two on its left; continue to next i
    }
    // No triple formed a triangle
    return 0;
}

int main() {
    int t;                 // number of test cases
    if (!(cin >> t)) return 0;  // safe exit if no input

    while (t--) {
        int n;             // size of the array
        cin >> n;

        // Dynamically allocate a plain C-style array (no vector)
        int *arr = new int[n];

        // Read the n numbers
        for (int i = 0; i < n; ++i) {
            cin >> arr[i];
        }

        // Compute and print the answer
        cout << largestPerimeter(arr, n) << '\n';

        // Free the memory we allocated
        delete[] arr;
    }
    return 0;
}
