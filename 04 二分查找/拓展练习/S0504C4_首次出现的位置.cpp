#include <bits/stdc++.h>
using namespace std;
/*
思路：升序数组（可重复），找 x 首次出现的位置（1-based），不存在输出 -1。
1、二分求第一个 >= x 的位置 lo（lower_bound）；
2、若 a[lo]==x 则输出 lo+1，否则 -1。
*/
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, q;
    cin >> n >> q;
    long long a[100005];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (q--) {
        long long x;
        cin >> x;
        int l = 1, r = n;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (a[mid] >= x) {
                r = mid - 1;
            } else
                l = mid + 1;
        }
        if (a[l] == x)
            cout << l << "\n";
        else
            cout << -1 << "\n";
    }
    return 0;
}
