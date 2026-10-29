#include <bits/stdc++.h>
using namespace std;
int n, a[100010], k, l, r, mid, ans = -1;
int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &a[i]);
        }
    scanf("%d", &k);
    // sort(a + 1, a + n + 1);
    l = 1;
    r = n;
    while (l <= r) {
        mid = l + (r - l) / 2;
        if (a[mid] > k) {
            r = mid - 1;
        } else if (a[mid] == k) {
            ans = mid;
            break;
        } else if (a[mid] < k) {
            l = mid + 1;
        }
    }
    cout << ans;
    return 0;
}