#include <bits/stdc++.h>
using namespace std;
/*
思路：二分段长 L，判断能切出的等长段数是否 >= k（每段整数 L，尾巴丢弃）。
1、check(L)：总段数 = sum(a[i]/L)，>= k 可行；
2、若 L=1 都切不出 k 段（总长 < k）输出 0；否则在 [1, max_a] 二分取最大 L。
*/
int n;
long long k, a[100005], maxa;
// L：表示在每段长度， 是否满足有 k 段
bool check(long long L) {
    long long sum = 0;
    for (int i = 1; i <= n; ++i) {
        sum += a[i] / L;
        if (sum >= k)
            return true;
    }
    return false;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> k;
    maxa = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        maxa = max(maxa, a[i]);
    }
    // if (!check(1)) {
    //     cout << 0 << endl;
    //     return 0;
    // }
    long long lo = 1, hi = maxa, ans = 0;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        // 如果可以，就找更大的L
        if (check(mid)) {
            ans = mid;
            lo = mid + 1;
        } else
            hi = mid - 1;
    }
    cout << ans << endl;
    return 0;
}
