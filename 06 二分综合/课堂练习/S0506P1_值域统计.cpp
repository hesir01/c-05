#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、货架价格升序（可能重复），q 次询问区间 [x, y] 内钢笔支数（含两端）；
2、用「两把界尺」：
   lower：第一个 >= x 的位置；
   upper：第一个 >  y 的位置；
   答案 = upper - lower（一夹就是区间内的个数）；
3、递归函数 low(l, r) / up(l, r) 手写二分界尺，不调用库函数；
4、每行输出一个查询答案（可能为 0）。
*/
int n, q, x, y, a[100005];

int main() {
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    while (q--) {
        scanf("%d%d", &x, &y);
        // 第二把界尺：第一个 > y
        printf("%td\n", (upper_bound(a + 1, a + n + 1, y) - lower_bound(a + 1, a + n + 1, x)));
    }
    return 0;
}
