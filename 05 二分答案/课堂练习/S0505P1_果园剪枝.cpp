#include <bits/stdc++.h>
using namespace std;
/*
思路：二分修剪高度 H，判断剪下的枝叶总量是否 >= m（每剪 1 米重 1 千克）。
1、check(H)：收集量 = sum(max(0, h[i]-H))，>= m 可行；
2、H 范围 [0, max_h]，二分取最大可行 H（m 用 long long）。
*/
int n;
long long m, h[100005], maxh;
bool check(long long H) {
    long long sum = 0;
    for (int i = 1; i <= n; ++i) {
        if (h[i] > H) sum += h[i] - H;
        if (sum >= m) return true;
    }
    return false;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m;
    maxh = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> h[i];
        maxh = max(maxh, h[i]);
    }
    long long lo = 0, hi = maxh, ans = 0;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (check(mid)) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    cout << ans << endl;
    return 0;
}
