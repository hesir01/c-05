#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、身高严格升序（互不相同），查询 [x, y] 内成员的身高差（最高 - 最矮）；
2、两把界尺定位这一小段：
   low(L, R)：第一个 >= x 的位置（最矮的下标）；
   up(L, R)：第一个 >  y 的位置（其前一个是最高）；
3、若 low >= up 说明区间内没人，输出 -1；
4、否则输出 a[up-1] - a[low]。
*/
int n, q, x, y, a[100005];

// 递归二分：求第一个 >= x 的位置（都小于 x 时返回 n+1）
int low(int L, int R) {
    if (L > R)
        return L; // 出口
    int mid = (L + R) / 2;
    if (a[mid] >= x)
        return low(L, mid - 1);
    return low(mid + 1, R);
}

// 递归二分：求第一个 > y 的位置（都不大于 y 时返回 n+1）
int up(int L, int R) {
    if (L > R)
        return L; // 出口
    int mid = (L + R) / 2;
    if (a[mid] > y)
        return up(L, mid - 1);
    return up(mid + 1, R);
}

int main() {
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    while (q--) {
        scanf("%d%d", &x, &y);
        int p1 = low(1, n); // 最矮者位置
        int p2 = up(1, n);  // 最高者位置 + 1
        if (p1 >= p2) {
            printf("-1\n"); // 区间内没人
        } else {
            printf("%d\n", a[p2 - 1] - a[p1]);
        }
    }
    return 0;
}
