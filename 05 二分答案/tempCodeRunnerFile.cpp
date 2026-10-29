#include <bits/stdc++.h>
using namespace std;
/*

思路：求最小跨越距离的最大值，本质就是 在保证最小跨越距离d 尽量大的同时
，保证搬走的石头 <= m

*/
long long L, n, m, a[50010];
long long l = 0, r, mid, ans;
bool check(long long x) {

    int c = 0; // 搬走的石头数量
    int la = 0;
    for (int i = 1; i <= n; i++) {
        // 当前两块石头的间距小于x
        if (a[i] - la < x) {
            c++; // 搬走的石头数量+1
        } else {
            la = a[i]; // 石头没搬走，就是下一次的起跳点
        }
        if (c > m)
            return false;
    }
    return L - la >= x; // 最后一块也要满足
}
int main() {

    cin >> L >> n >> m;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    l = 1, r = L, ans = 0;
    while (l <= r) {
        mid = l + (r - l) /  2;
        // 假设mid为最短的跳跃距离的最大值
        if (check(mid)) {
            ans = mid;
            l = mid + 1;
        } else
            r = mid - 1;
    }
    cout << ans << endl;
    return 0;
}
