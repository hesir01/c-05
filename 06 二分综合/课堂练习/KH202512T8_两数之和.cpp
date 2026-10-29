#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、多组测试：每组 n 个升序整数 + 目标 x，判断能否找到 i != j 使 a[i]+a[j]==x；
2、对每个 a[i]，用二分查找 x - a[i] 是否存在（且位置 != i）；
3、递归函数 bs(l, r, val)：在 a[l..r] 中找 val；
   出口：l > r 返回 0（不存在）；
4、每组判断后输出 Yes / No。
注意：n 最大 10^6，数组要开够；若 x-a[i] == a[i] 需确认该值至少出现 2 次。
*/
int n, x;
long long a[1000005];

// 递归二分：在 a[l..r] 中找 val，返回位置（不存在返回 0）
int bs(int l, int r, long long val) {
    if (l > r) return 0;                    // 出口
    int mid = (l + r) / 2;
    if (a[mid] == val) return mid;
    if (a[mid] > val) return bs(l, mid - 1, val);
    return bs(mid + 1, r, val);
}

// 判断是否存在 i != j 使 a[i]+a[j] == x
bool solve() {
    for (int i = 1; i <= n; ++i) {
        long long need = (long long)x - a[i];
        int p = bs(1, n, need);
        if (p == 0) continue;               // 没找到
        if (p != i) return true;            // 位置不同，满足
        // 找到的是自己：检查是否有重复值
        if ((p > 1 && a[p - 1] == need) || (p < n && a[p + 1] == need)) return true;
    }
    return false;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        scanf("%d", &n);
        for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);
        scanf("%d", &x);
        puts(solve() ? "Yes" : "No");
    }
    return 0;
}
