#include <bits/stdc++.h>
using namespace std;
/*
思路：把起点 0、终点 L 与中间踏脚石一起排序，二分最小跳距 d，贪心判断能否在移走
<= m 块石头后过河。 1、数组 s = [0] + 中间石头升序 + [L]； 2、check(d)：从 0
出发，间距 >= d 就保留该石头，否则移走（计数），最后必须能跳到 L； 若移除数 <= m
且能到达 L 则可行； 3、d 范围 [1, L]，二分取最小可行 d。
*/
int n, m;
long long L, a[50005], s[50007];
bool check(long long d) {
    int removed = 0;
    long long prev = 0;            // 当前所在位置
    for (int i = 1; i <= n; ++i) { // 只遍历中间石头
        if (s[i] - prev >= d)
            prev = s[i]; // 间距够则保留
        else
            removed++; // 否则移走
        if (removed > m)
            return false;
    }
    return (s[n + 1] - prev >= d); // 终点 L 必须能跳到
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> L >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    s[0] = 0;
    for (int i = 1; i <= n; ++i)
        s[i] = a[i];
    s[n + 1] = L;
    long long lo = 1, hi = L, ans = 0;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (check(mid)) {
            ans = mid;
            lo = mid + 1;
        } else
            hi = mid - 1;
    }
    cout << ans << endl;
    return 0;
}
