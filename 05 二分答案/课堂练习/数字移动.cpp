#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
int n, a[N];
int ma = INT_MIN;
int mi = INT_MAX;
int l, r, mid;
bool check(int x) {
    // 把大于x的都存到b 数组中，相当于 移动了小于等于 x的，剩余的 > x
    // 的如果相邻并且相等说明就不需要再移动了，就是好的
    int b[N] = {0};
    int k = 0;
    for (int i = 1; i <= n; i++) {
        if (a[i] > x) {
            b[++k] = a[i];
        }
    }
    if (k == 0)
        return true;

    for (int i = 1; i <= k; i += 2) {
        // 两两判断 ， 防止越界
        if (b[i] != b[i + 1] || i + 1 > k)
            return false;
    }
    return true;
}

int main() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        r = max(a[i], r);
        l = min(a[i], l);
    }

    int ans = 0;
    while (l <= r) {
        mid = (l + r) >> 1;
        // mid:当前消耗的体力，想找更小的体重消耗，所以这个是找嘴边
        if (check(mid)) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    cout << ans << endl;

    return 0;
}
