#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、密码升序（可能重复），一次查询要报：起始格号、结束格号、格子总数；
2、两把界尺：
   low(L, R)：第一个 >= x 的位置（即起始格号）；
   up(L, R)：第一个 >  x 的位置；
   存在时：起始 = low，结束 = up - 1，个数 = up - low；
3、递归函数手写二分界尺；
4、若 a[low] != x（说明 x 不存在）输出 -1。
*/
int n, q, x, a[100005];

// 递归二分：求第一个 >= x 的位置（都小于 x 时返回 n+1）
int low(int L, int R) {
    if (L > R)
        return L; // 出口
    int mid = (L + R) / 2;
    if (a[mid] >= x)
        return low(L, mid - 1);
    return low(mid + 1, R);
}

// 递归二分：求第一个 > x 的位置（都不大于 x 时返回 n+1）
int up(int L, int R) {
    if (L > R)
        return L; // 出口
    int mid = (L + R) / 2;
    if (a[mid] > x)
        return up(L, mid - 1);
    return up(mid + 1, R);
}

int main() {
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    while (q--) {
        scanf("%d", &x);
        int p1 = low(1, n); // 起始格号
        int p2 = up(1, n);  // 结束格号 + 1
        if (p1 > n || a[p1] != x) {
            printf("-1\n"); // 不存在
        } else {
            printf("%d %d %d\n", p1, p2 - 1, p2 - p1);
        }
    }
    return 0;
}
