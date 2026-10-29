#include <bits/stdc++.h>
using namespace std;
/*
思路：身高降序数组（可重复），统计身高等于 h 的人数。
1、二分求 lo=第一个 <= h 的位置（降序下的下界），hi=第一个 < h 的位置；
2、人数 = hi - lo（可能为 0）。
*/
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, q;
    cin >> n >> q;
    long long a[100005];
    for (int i = 0; i < n; ++i) cin >> a[i];
    while (q--) {
        long long h;
        cin >> h;
        int l, r, mid;
        // 第一个 <= h
        l = 0; r = n; int lo = n;
        while (l < r) {
            mid = (l + r) / 2;
            if (a[mid] <= h) { lo = mid; r = mid; }
            else l = mid + 1;
        }
        // 第一个 < h
        l = 0; r = n; int hi = n;
        while (l < r) {
            mid = (l + r) / 2;
            if (a[mid] < h) { hi = mid; r = mid; }
            else l = mid + 1;
        }
        cout << hi - lo << "\n";
    }
    return 0;
}
