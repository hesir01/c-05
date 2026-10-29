#include <bits/stdc++.h>
using namespace std;
/*
思路（循环版，while(l<=r) 闭区间）：
1、数组有序不递减，找 x 最后一次出现的位置（右侧边界 = 第一个 > x 的位置 - 1）；
2、循环求第一个 > x 的位置 ans（初始 r）；
   - a[mid] > x：记 ans=mid，继续向左 r=mid-1；
   - 否则 l=mid+1；
3、最后一个等于 x 的位置 = ans - 1；若该位置对应元素 == x 输出它，否则 -1；
4、main 处理 q 次查询。
*/
int n, q, x, a[1000005];

// 循环二分：求第一个 > x 的位置
int upper(int l, int r) {
    int ans = r;                                  // 候选初始为右端点
    while (l <= r) {
        int mid = (l + r) / 2;
        if (a[mid] > x) { ans = mid; r = mid - 1; }   // 答案在左半（含 mid）
        else l = mid + 1;                          // 答案在右半
    }
    return ans;
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    scanf("%d", &q);
    while (q--) {
        scanf("%d", &x);
        int p = upper(1, n) - 1;
        if (p >= 1 && a[p] == x) printf("%d\n", p);
        else printf("-1\n");
    }
    return 0;
}
