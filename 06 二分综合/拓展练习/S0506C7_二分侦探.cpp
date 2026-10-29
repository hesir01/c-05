#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、模拟标准二分模板的播报过程：l = 1, r = n；
2、while (l <= r)：
   mid = (l + r) / 2（下取整）；
   先输出 mid；
   a[mid] == x：输出 found，本局结束；
   a[mid] <  x：输出 right，l = mid + 1；
   a[mid] >  x：输出 left，r = mid - 1；
3、循环结束还没找到：输出 -1；
4、每个查询独立重新开始。
*/
int n, q, x, a[1005];

int main() {
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    while (q--) {
        scanf("%d", &x);
        int l = 1, r = n;
        bool found = false;
        while (l <= r) {
            int mid = (l + r) / 2;
            printf("%d\n", mid); // 先播报 mid
            if (a[mid] == x) {
                puts("found");
                found = true;
                break;
            }
            if (a[mid] < x) {
                puts("right");
                l = mid + 1;
            } else {
                puts("left");
                r = mid - 1;
            }
        }
        if (!found)
            puts("-1"); // 循环结束未找到
    }
    return 0;
}
