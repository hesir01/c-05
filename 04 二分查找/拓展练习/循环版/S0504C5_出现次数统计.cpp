#include <bits/stdc++.h>
using namespace std;
/*
思路：升序数组，统计 x 出现次数 = 第一个 > x 的位置 - 第一个 >= x 的位置。
1、二分求 lo=第一个 >= x，hi=第一个 > x（左闭右开区间 [l, r)）；
2、次数 = hi - lo（可能为 0）。
*/
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, q;
    cin >> n >> q;
    long long a[100005];
    for (int i = 0; i < n; ++i) cin >> a[i];
    while (q--) {
        long long x;
        cin >> x;
        int l, r, mid;
        // 第一个 >= x
        l = 0; r = n; int lo = n;
        while (l < r) {
            mid = (l + r) / 2;
            if (a[mid] >= x) { lo = mid; r = mid; }
            else l = mid + 1;
        }
        // 第一个 > x
        l = 0; r = n; int hi = n;
        while (l < r) {
            mid = (l + r) / 2;
            if (a[mid] > x) { hi = mid; r = mid; }
            else l = mid + 1;
        }
        cout << hi - lo << "\n";
    }
    return 0;
}
