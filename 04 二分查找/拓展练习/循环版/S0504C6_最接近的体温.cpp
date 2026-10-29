#include <bits/stdc++.h>
using namespace std;
/*
思路：严格升序数组，找最接近 x 的元素（距离相同取较小值）。
1、二分求第一个 >= x 的位置 idx（lower_bound，左闭右开区间 [l, r)）；
2、候选为 a[idx]（若存在）与 a[idx-1]（若存在），比较绝对差，
   平局时取数值较小的那个。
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
        int l = 0, r = n, idx = n;
        while (l < r) {
            int mid = (l + r) / 2;
            if (a[mid] >= x) { idx = mid; r = mid; }
            else l = mid + 1;
        }
        long long best, bd;
        if (idx < n) { best = a[idx]; bd = llabs(best - x); }
        else { best = a[n - 1]; bd = llabs(best - x); }
        if (idx > 0) {
            long long cand = a[idx - 1];
            long long d = llabs(cand - x);
            if (d < bd || (d == bd && cand < best)) { best = cand; bd = d; }
        }
        cout << best << "\n";
    }
    return 0;
}
