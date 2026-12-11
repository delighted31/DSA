#include <iostream>   
using namespace std; 

// [04] Decide if arr[0..n-1] can be split into 3 equal-sum non-empty parts
bool canThreePartsEqualSum(int* arr, int n) {                 // [05]
    if (n < 3) return false;                                  // [06] need 3 non-empty parts

    long long total = 0;                                      // [07] use 64-bit to be safe
    for (int i = 0; i < n; ++i) total += arr[i];              // [08] compute total sum

    if (total % 3 != 0) return false;                         // [09] if not divisible by 3, impossible
    long long target = total / 3;                             // [10]
    long long pref = 0;                                       // [11] running prefix sum
    bool firstCutFound = false;                               // [12] did we see prefix == target yet?

    // [13] we only iterate until n-2 (i < n-1) because second cut must be before last element
    for (int i = 0; i < n - 1; ++i) {                         // [14]
        pref += arr[i];                                       // [15] extend prefix to include arr[i]

        if (!firstCutFound && pref == target) {               // [16] first cut achieved?
            firstCutFound = true;                             // [17] mark it and keep going
        } else if (firstCutFound && pref == 2 * target) {     // [18] second cut achieved?
            // [19] i is at the end of the second part; since i < n-1, third part is non-empty
            return true;                                      // [20] success
        }
    }
    return false;                                             // [21] never got both cuts
}

int main() {                                                  // [22]
    int t;                                                    // [24] number of test cases
    if (!(cin >> t)) return 0;                                // [25] if no input, exit
    while (t--) {                                             // [26] process each test
        int n;                                                // [27] array size
        cin >> n;                                             // [28]
        int* a = new int[n];                                  // [29] dynamic array (no vector)
        for (int i = 0; i < n; ++i) cin >> a[i];              // [30] read elements

        bool ok = canThreePartsEqualSum(a, n);                // [31] core check
        cout << (ok ? "true" : "false") << '\n';              // [32] print result

        delete[] a;                                           // [33] free memory
    }
    return 0;                                                 // [34]
}
