#include <bits/stdc++.h>
using namespace std;
int mid, l, r;
int a[1000005], b[1000005], n, m;
bool fun(int l, int r, int x) {
    while (l <= r) {
        mid = l + (r - l) / 2;
        if (a[mid] == x)
            return ture;
        else if (a[mid] > x)
            r = mid - 1;
        else
            l = mid + 1;
    }
    return false;
}
int main() {
    cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    for (int i = 1; i <= m; i++) {
        cin >> b[i];
    }
    sort(a + 1, a + n + 1);
    sort(b + 1, b + m + 1);

    return 0;
}
