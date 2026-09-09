#include <bits/stdc++.h>
using namespace std;
/*
思路：二分第 k 小的两两距离 d，用双指针统计距离 <= d 的点对个数。
1、check(d)：排序后，对每个 i，j 指向最靠后满足 x[j]-x[i]<=d 的位置，
   点对贡献 j-i；总数 >= k 则第 k 小距离 <= d；
2、d 范围 [0, 最大距离]，二分取最小满足的 d。
*/
int n;
long long k, x[2005];
long long countPairs(long long d) {
    long long tot = 0;
    int j = 1;
    for (int i = 0; i < n; ++i) {
        while (j < n && x[j] - x[i] <= d) j++;
        tot += (j - i - 1);
    }
    return tot;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> k;
    for (int i = 0; i < n; ++i) cin >> x[i];
    sort(x, x + n);
    long long hi = 0;
    for (int i = 1; i < n; ++i) hi = max(hi, x[i] - x[0]);
    long long lo = 0, ans = hi;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (countPairs(mid) >= k) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    cout << ans << endl;
    return 0;
}
