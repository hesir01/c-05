// 思路：二分答案 + 贪心检验
// 1. 问题等价于：给定最大载量上限 x，问能否把行李按顺序分成不超过 k 段，每段和都不超过 x。
// 2. 下界为所有行李中最重的一件（至少要能装下最重的一件），上界为所有行李重量之和（全部装一辆车）。
// 3. 二分 x：对每个候选 x，用贪心从左到右装车——能装就继续装，装不下（加上当前件会超 x）就开下一辆车。
//    统计需要的车辆数 cnt，若 cnt <= k 说明 x 可行，否则不可行。
// 4. 找到最小的可行 x 即为答案（最大载量的最小值）。
// 5. 重量可能很大，用 long long 防溢出。

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 100005;
int n, k;
ll a[MAXN];

// 检查：最大载量限制为 limit 时，是否能在 k 辆车内装完
bool check(ll limit) {
    int cnt = 1;          // 当前已用车辆数，至少 1 辆
    ll sum = 0;           // 当前这辆车已装的累计重量
    for (int i = 0; i < n; ++i) {
        if (sum + a[i] <= limit) {
            sum += a[i];  // 还能装下，继续装
        } else {
            cnt++;        // 装不下了，开下一辆车
            sum = a[i];   // 当前件放到新车
            if (sum > limit) return false; // 单件就超上限，必不可能
        }
    }
    return cnt <= k;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> k;
    ll left = 0, right = 0, ans = -1;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        left = max(left, a[i]);   // 下界：最重的一件
        right += a[i];            // 上界：全部重量之和
    }
    // 二分最小可行的最大载量（闭区间 [left, right]）
    while (left <= right) {
        ll mid = left + (right - left) / 2;
        if (check(mid)) {
            ans = mid;            // mid 可行，记录答案，尝试更小的上限
            right = mid - 1;
        } else {
            left = mid + 1;       // mid 不可行，必须更大
        }
    }
    cout << ans << "\n";
    return 0;
}
