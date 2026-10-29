#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、数组有序不递减，q 次查询：找第一个 >= x 的元素的位置；
2、循环二分 lower（左闭右开区间 [l, r)）：
   - 若 a[mid] >= x，答案在左半（含 mid），r = mid；
   - 否则答案在右半，l = mid + 1；
   - while (l < r) 循环，退出时 ans 即第一个 >= x 的位置（ans == n+1
表示不存在）； 3、若 a[p] >= x 输出 p，否则输出 -1； 4、main 处理 q 次查询。
*/
int n, q, x, a[1000005];

// 循环二分（while(l<r)）：求第一个 >= x 的位置
int lower(int n, int x) {
    int l = 1, r = n; // 左闭右开 [1, n+1)
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (a[mid] >= x) {
            r = mid - 1;
        } // 缩右边界
        else
            l = mid + 1; // 缩左边界
    }
    return l;
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    scanf("%d", &q);
    while (q--) {
        scanf("%d", &x);
        int p = lower(n, x);
        if (p <= n && a[p] >= x)
            printf("%d ", p); // 第一个 >= x 的位置
        else
            printf("-1 ");
    }
    return 0;
}
