// 思路：前缀和 + 二分答案（二分子段长度）
// 1. 目标：找一段连续的工序，总时长 >= S，且长度（工序数）尽可能小。
// 2. 因为每项时长 >= 1，子段越长总和越大，存在单调性，可以二分"长度 len"。
// 3. 预处理前缀和 pre[i] = a[0..i-1] 之和，可在 O(1) 内得到任意长度为 len 的子段和。
// 4. 检查函数：是否存在长度为 len 的连续子段，其和 >= S。枚举起点 i，看 pre[i+len]-pre[i] 是否 >= S。
// 5. 二分 len ∈ [1, n]，找到最小可行长度；若即使全段(长度 n) 的和仍 < S，输出 -1。
// 6. S 与部分和可能达到 1e14，用 long long。

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 100005;
int n;
ll S;
ll a[MAXN], pre[MAXN];   // pre[i] 表示前 i 项前缀和

// 检查：是否存在长度为 len 的连续子段，其和 >= S
bool check(int len) {
    for (int i = 0; i + len <= n; ++i) {
        if (pre[i + len] - pre[i] >= S) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> S;
    pre[0] = 0;
    ll total = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        total += a[i];
        pre[i + 1] = pre[i] + a[i];
    }
    if (total < S) {          // 全部工序加起来都不够 S
        cout << -1 << "\n";
        return 0;
    }
    int left = 1, right = n;
    int ans = -1;
    while (left <= right) {          // 闭区间 [left, right]
        int mid = left + (right - left) / 2;
        if (check(mid)) {
            ans = mid;        // mid 可行，记录答案，尝试更小
            right = mid - 1;
        } else {
            left = mid + 1;   // mid 不可行，需要更大
        }
    }
    cout << ans << "\n";
    return 0;
}
