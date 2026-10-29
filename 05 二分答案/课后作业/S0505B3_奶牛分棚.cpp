#include <bits/stdc++.h>
using namespace std;
/*
思路：先排序隔间位置，二分最小间距 d，贪心放置奶牛判断是否 >= m 头。
1、check(d)：第一头牛放 x[0]，之后每头牛放在与上一头距离 >= d 的最靠前隔间；
2、能放下 >= m 头则 d 可行；在 [0, x[n-1]-x[0]] 二分取最大 d。
*/
int n, m;
long long x[100005];
bool check(long long d) {
    int cnt = 1;
    long long last = x[1];         // 第一头牛放在第一个隔间 x[1]
    for (int i = 2; i <= n; ++i) { // 从第二个隔间起逐个判断能否放牛
        if (x[i] - last >= d) {
            cnt++;
            last = x[i];
        }
    }
    return cnt >= m;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    sort(x + 1, x + n + 1); // 排序
    long long lo = 0, hi = x[n] - x[1], ans = 0;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        // mid: 最小间隔 ， 如果可以，看看更小的
        if (check(mid)) {
            ans = mid;
            lo = mid + 1; 
        } else
            hi = mid - 1;
    }
    cout << ans << endl;
    return 0;
}
