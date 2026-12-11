// Greedy: Maximize Sum After K Negations (no vector version)
#include <iostream>   // for cin, cout
#include <algorithm>  // for sort
#include <climits>    // for INT_MAX

using namespace std;

long long maximizeSumAfterKNegations(int *a, int n, int k) {
    // 1) Sort so negatives come first (most negative earliest)
    sort(a, a + n);

    // 2) Flip as many negatives as possible, left to right
    int i = 0;
    while (i < n && k > 0 && a[i] < 0) {
        a[i] = -a[i];   // make it positive
        ++i;            // next element
        --k;            // one flip used
    }

    // 3) Compute sum and track smallest absolute value
    long long sum = 0;
    int min_abs = INT_MAX;      // track the minimum |value|
    for (int j = 0; j < n; ++j) {
        sum += a[j];
        int absj = (a[j] < 0) ? -a[j] : a[j];
        if (absj < min_abs) min_abs = absj;
    }

    // 4) If flips left are odd, flip the smallest-abs element once
    if (k % 2 == 1) {
        sum -= 2LL * min_abs;   // equivalent to flipping it once more
    }

    return sum;
}

int main() {
    int t;
    if (!(cin >> t)) return 0;     // number of test cases

    while (t--) {
        int n, k;
        cin >> n >> k;             // array size and number of flips

        int *a = new int[n];       // dynamic array (no vector)
        for (int i = 0; i < n; ++i) cin >> a[i];

        long long ans = maximizeSumAfterKNegations(a, n, k);
        cout << ans << '\n';

        delete[] a;                // free memory
    }
    return 0;
}
