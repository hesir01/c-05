#include <bits/stdc++.h>
using namespace std;
/*
思路（循环版，while(l<=r) 闭区间）：
1、数组有序不递减，找 x 第一次出现的位置（左侧边界 = 第一个 >= x）；
2、维护闭区间 [l, r]，用 ans 记录候选（初始为 r，即全 < x 时返回末尾）；
   - a[mid] >= x：mid 可能是答案，记 ans=mid，继续向左 r=mid-1；
   - 否则 l=mid+1；
   - 循环条件 l <= r；
3、若 a[p] == x 输出 p，否则 -1；main 处理 q 次查询。
*/
int n, q, x, a[1000005];

// 循环二分：求第一个 >= x 的位置
int lower(int l, int r) {
    int ans = r;                                  // 候选初始为右端点
    while (l <= r) {
        int mid = (l + r) / 2;
        if (a[mid] >= x) { ans = mid; r = mid - 1; }  // 答案在左半（含 mid）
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
        int p = lower(1, n);
        if (a[p] == x) printf("%d\n", p);
        else printf("-1\n");
    }
    return 0;
}
