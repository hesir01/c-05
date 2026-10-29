#include <bits/stdc++.h>
using namespace std;

// 思路：
// 1. 用分治法判断区间 [l, r] 内的编号是否按非递减顺序排列
// 2. 递归边界：当区间只剩一个元素（l == r）时，单个元素一定是有序的，返回 true
// 3. 否则把区间切成左右两半：左半有序 且 右半有序 且 中间相邻位置 a[mid] <= a[mid+1]
// 4. 三者同时成立，整个区间才是有序的
int a[105];

// 分治判断区间 [l, r] 是否非递减
bool solve(int l, int r) {
    if (l == r) return true;                 // 单个元素，一定有序
    int mid = (l + r) / 2;                   // 取中点分成左右两半
    bool leftOk = solve(l, mid);             // 左半区间是否有序
    bool rightOk = solve(mid + 1, r);        // 右半区间是否有序
    // 左右都有序，且中间衔接处没有下降，整个区间才有序
    return leftOk && rightOk && (a[mid] <= a[mid + 1]);
}

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    if (solve(1, n)) cout << "YES" << endl;  // 整体有序
    else cout << "NO" << endl;               // 存在下降，无序
    return 0;
}
