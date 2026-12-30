// 思路：前缀和 + 二分答案（二分子段长度）
// 1. 目标：找一段连续的工序，总时长 >= S，且长度（工序数）尽可能小。
// 2. 因为每项时长 >= 1，子段越长总和越大，存在单调性，可以二分"长度 len"。
// 3. 数组从 1 开始存：pre[i] = a[1] + ... + a[i]（第 i 个位置存前 i 项之和），pre[0] = 0。
// 4. 检查函数：是否存在长度为 len 的连续子段，其和 >= S。枚举段尾 i，看 pre[i]-pre[i-len] 是否 >= S。
// 5. 二分 len ∈ [1, n]，找到最小可行长度；若 pre[n] < S，输出 -1。
// 6. S 与部分和可能达到 1e14，用 long long。

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 100005;
int n;
ll S;
ll a[MAXN], pre[MAXN];   // a[1..n]，pre[i] = 前 i 项之和

// 检查：是否存在长度为 len 的连续子段，其和 >= S
bool check(int len) {
    for (int i = len; i <= n; ++i) {
        if (pre[i] - pre[i - len] >= S) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> S;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        pre[i] = pre[i - 1] + a[i];   // 第 i 个位置存前 i 项之和
    }
    if (pre[n] < S) {          // 全部工序加起来都不够 S
        cout << -1 << "\n";
        return 0;
    }
    int l = 1, r = n;     // 二分段长，闭区间 [l, r]
    int ans = -1;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (check(mid)) {
            ans = mid;        // mid 可行，记录答案，尝试更小
            r = mid - 1;
        } else {
            l = mid + 1;      // mid 不可行，需要更大
        }
    }
    cout << ans << "\n";
    return 0;
}
