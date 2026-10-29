#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、数组 A 与 B 均无重复元素，求同时在两数组中出现的数的个数；
2、把 A 排序，对 B 中每个数用 while(l<=r) 闭区间二分查找是否在 A 中；
3、main 统计并在两数组中都出现的数的个数并输出。
*/
int n, m, a[1000005], b[1000005];

// 循环二分（while(l<=r) 闭区间）：在 a[l..r]（1-based）中找 x
bool bs(int l, int r, int x) {
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (a[mid] == x) return true;             // 命中
        if (a[mid] > x) r = mid - 1;              // 去左半
        else l = mid + 1;                         // 去右半
    }
    return false;                                 // 区间空，不存在
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i) scanf("%d", &b[i]);
    sort(a + 1, a + n + 1);                       // A 排序
    int cnt = 0;
    for (int i = 1; i <= m; ++i) {
        if (bs(1, n, b[i])) cnt++;               // B 中元素在 A 中出现
    }
    printf("%d\n", cnt);
    return 0;
}
