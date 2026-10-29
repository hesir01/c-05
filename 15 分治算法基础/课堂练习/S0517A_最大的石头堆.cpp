#include <bits/stdc++.h>
using namespace std;

// 思路：
// 1. 用分治法求区间 [l, r] 内石头数量的最大值
// 2. 递归边界：当区间只剩一个元素（l == r）时，这个元素就是该区间的最大值
// 3. 否则把区间从中间切成左右两半，分别求出左半区间和右半区间的最大值
// 4. 整个区间的最大值 = max(左半区间最大值, 右半区间最大值)
long long a[105];

// 分治求区间 [l, r] 的最大值
long long solve(int l, int r) {
    if (l == r) return a[l];                 // 区间内只有一个数，它就是最大值
    int mid = (l + r) / 2;                   // 取中间点把区间分成两半
    long long leftMax = solve(l, mid);       // 递归求左半区间最大值
    long long rightMax = solve(mid + 1, r);  // 递归求右半区间最大值
    return max(leftMax, rightMax);           // 取两部分较大者
}

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    cout << solve(1, n) << endl;  // 求整个区间的最大值
    return 0;
}
