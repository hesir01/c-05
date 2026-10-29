#include <bits/stdc++.h>
using namespace std;
/*
思路（循环版，while(l<=r) 闭区间）：
1、把第 1 组数排序，对第 2 组每个数二分查找是否在第 1 组中出现；
2、出现的数收集、排序输出（从小到大，保留重复）；
3、循环 bs(l, r, x)：闭区间 [l,r] 找 x，找到返回 true，否则 false；
4、main 读入两组数，输出所有满足条件的数。
*/
int n, m, a[1000005], b[1000005], ans[1000005], cnt;

// 循环二分：在 a[l..r] 中找 x
bool bs(int l, int r, int x) {
    while (l <= r) {
        int mid = (l + r) / 2;
        if (a[mid] == x) return true;
        if (a[mid] > x) r = mid - 1;
        else l = mid + 1;
    }
    return false;
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i) scanf("%d", &b[i]);
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= m; ++i) {
        if (bs(1, n, b[i])) ans[++cnt] = b[i];
    }
    sort(ans + 1, ans + cnt + 1);
    for (int i = 1; i <= cnt; ++i) printf("%d ", ans[i]);
    printf("\n");
    return 0;
}
