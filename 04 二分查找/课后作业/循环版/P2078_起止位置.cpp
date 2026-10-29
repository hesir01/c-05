#include <bits/stdc++.h>
using namespace std;
/*
思路：年龄数组有序，查询 x 的首次位置和末次位置：
   首次 = 第一个 >= x 的位置（左侧边界 lower）；
   末次 = 第一个 > x 的位置 - 1（upper - 1）；
2、循环二分 lower / upper（左闭右开区间 [l, r)）：
   - a[mid] >= x（或 > x）时答案在左半（含 mid），r = mid；否则 l = mid + 1；
   - while (l < r) 循环，退出时 ans 即对应位置（ans == n+1 表示不存在）；
3、若 a[首次] == x 输出 首次 末次，否则输出 -1 -1。
*/
int n, q, x, a[1000005];

// 循环二分（while(l<r)）：求第一个 >= x 的位置
int lower(int n, int x) {
    int l = 1, r = n + 1, ans = n + 1;
    while (l < r) {
        int mid = (l + r) / 2;
        if (a[mid] >= x) { ans = mid; r = mid; }
        else l = mid + 1;
    }
    return ans;
}

// 循环二分（while(l<r)）：求第一个 > x 的位置
int upper(int n, int x) {
    int l = 1, r = n + 1, ans = n + 1;
    while (l < r) {
        int mid = (l + r) / 2;
        if (a[mid] > x) { ans = mid; r = mid; }
        else l = mid + 1;
    }
    return ans;
}

int main() {
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    while (q--) {
        scanf("%d", &x);
        int L = lower(n, x);                        // 首次位置
        if (L <= n && a[L] == x) {
            int R = upper(n, x) - 1;                // 末次位置
            printf("%d %d\n", L, R);
        } else {
            printf("-1 -1\n");
        }
    }
    return 0;
}
