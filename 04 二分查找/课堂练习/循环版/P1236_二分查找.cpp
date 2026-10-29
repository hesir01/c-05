#include <bits/stdc++.h>
using namespace std;
/*
思路（循环版，while(l<=r) 闭区间）：
1、数组递增无重复，用二分查找 x；
2、维护闭区间 [l, r]，mid = (l+r)/2：
   - a[mid] == x 直接返回 mid（位置从 1 开始）；
   - a[mid] > x 收缩右端 r = mid-1；
   - 否则收缩左端 l = mid+1；
   - 循环条件 l <= r，退出时未找到返回 -1；
3、main 读入数组，调用 bs(1,n) 输出位置或 -1。
*/
int n, x, a[1000005];

// 循环二分查找：在 a[l..r] 中找 x，返回位置（从 1 开始），找不到返回 -1
int bs(int l, int r) {
    while (l <= r) {                              // 闭区间：区间非空就继续
        int mid = (l + r) / 2;
        if (a[mid] == x) return mid;             // 找到
        if (a[mid] > x) r = mid - 1;             // 去左半
        else l = mid + 1;                        // 去右半
    }
    return -1;                                    // 出口：区间为空
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    scanf("%d", &x);
    int pos = bs(1, n);
    printf("%d\n", pos);
    return 0;
}
