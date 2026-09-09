#include <bits/stdc++.h>
using namespace std;
/*
思路：排序后，最优的 m 张一定是连续的一段；
枚举左端点 i，跨度 = x[i+m-1]-x[i]，取最小。
（排序 + 滑窗，O(n log n)。）
*/
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    long long x[100005];
    for (int i = 0; i < n; ++i) cin >> x[i];
    sort(x, x + n);
    long long ans = 1e18;
    for (int i = 0; i + m <= n; ++i) {
        ans = min(ans, x[i + m - 1] - x[i]);
    }
    cout << ans << endl;
    return 0;
}
