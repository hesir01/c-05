#include <bits/stdc++.h>
using namespace std;
/*
思路（循环版，while(l<=r) 闭区间）：
1、学校分数线排序后，对每个学生的估分 b：
   用二分找第一个 >= b 的位置 p；与 b 差最小的分数线在 a[p] 和 a[p-1] 中选；
2、循环 lower(l, r, b)：闭区间求第一个 >= b 的位置（ans 初始 r）；
3、main 对每个学生输出最小差值。
*/
int n, m, a[1000005];

// 循环二分：在 a[l..r] 中找第一个 >= b 的位置
int lower(int l, int r, int b) {
    int ans = r;                                  // 候选初始为右端点
    while (l <= r) {
        int mid = (l + r) / 2;
        if (a[mid] >= b) { ans = mid; r = mid - 1; }
        else l = mid + 1;
    }
    return ans;
}

int main() {
    scanf("%d%d", &m, &n);
    for (int i = 1; i <= m; ++i) scanf("%d", &a[i]);
    sort(a + 1, a + m + 1);
    while (n--) {
        int b;
        scanf("%d", &b);
        int p = lower(1, m, b);
        int diff = abs(a[p] - b);
        if (p > 1) diff = min(diff, abs(a[p - 1] - b));
        printf("%d\n", diff);
    }
    return 0;
}
