#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、先排序（相同标号的气球是不同气球，要按位置计数，排序后枚举不会漏）；
2、枚举 i（1..n），目标值 need = t - a[i]，
   在 i 之后（i+1..n）二分找出 need 的出现次数，
   每个出现位置 j 都与 i 配成一对（i < j）；
3、递归函数 low(L, R, val) 找第一个 >= val 的位置；
   递归函数 up(L, R, val) 找第一个 > val 的位置；
   个数 = up - low；
4、累加所有 i 的配对数（64 位整数）。
*/
int n;
long long t, a[100005], ans;

// 递归二分：在 a[L..R] 中求第一个 >= val 的位置（都小于 val 时返回 R+1）
int low(int L, int R, long long val) {
    if (L > R) return L;                    // 出口
    int mid = (L + R) / 2;
    if (a[mid] >= val) return low(L, mid - 1, val);
    return low(mid + 1, R, val);
}

// 递归二分：在 a[L..R] 中求第一个 > val 的位置（都不大于 val 时返回 R+1）
int up(int L, int R, long long val) {
    if (L > R) return L;                    // 出口
    int mid = (L + R) / 2;
    if (a[mid] > val) return up(L, mid - 1, val);
    return up(mid + 1, R, val);
}

int main() {
    scanf("%d%lld", &n, &t);
    for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);
    sort(a + 1, a + n + 1);                 // 排序后二分
    for (int i = 1; i <= n; ++i) {
        long long need = t - a[i];
        int p1 = low(i + 1, n, need);       // 只在 i 之后找，保证 i < j
        int p2 = up(i + 1, n, need);
        ans += p2 - p1;                     // need 的出现次数都与 a[i] 配对
    }
    printf("%lld\n", ans);
    return 0;
}
