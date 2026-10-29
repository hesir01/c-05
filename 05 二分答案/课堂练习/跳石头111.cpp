#include <bits/stdc++.h>
using namespace std;
int a[50010], L, n, m;

// 求最短跳跃距离的最大值，这里要知道，最短跳跃距离越大，需要搬走的石头就越多
bool check(int d) {

    int c = 0;
    int q = 0; // 前一个点
    for (int i = 1; i <= n; i++) {
        if (a[i] - q < d)
            c++; // 就是搬走这一块石头
        else
            q = a[i];
    }
    // 注意最后一块，终点的石头
    if (L - q < d)
        c++;
    return c <= m;
}
int main() {

    cin >> L >> n >> m;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    int l = 0, r = L, ans = 0;
    while (l <= r) {
        int mid = (l + r) / 2; // 最短跳跃距离为mid的时候，是否满足条件
        // 如果满足条件，就是搬走的石头是 <= m 的，那就说明还可以更大
        if (check(mid)) {
            ans = mid;
            l = mid + 1;
        } else
            r = mid - 1;
    }

    cout << ans << endl;

    return 0;
}
