#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、单组数据：第一行 n 和 t，第二行 n 个整数（未排序）；
2、先把卡片排序，再拿起每张 a[i]，用二分在右侧找 t - a[i]；
3、递归函数 bs(l, r, val)：在 a[l..r] 中找 val；
   出口：l > r 返回 0（不存在）；
4、找到任一配对即输出 Yes，全部扫完没有则输出 No。
注意：两张卡必须不同位置；若 t-a[i] == a[i] 需确认该值至少出现 2 次。
*/
int n;
long long t, a[100005];

// 递归二分：在 a[l..r] 中找 val，返回位置（不存在返回 0）
int bs(int l, int r, long long val) {
    if (l > r) return 0;                    // 出口
    int mid = (l + r) / 2;
    if (a[mid] == val) return mid;
    if (a[mid] > val) return bs(l, mid - 1, val);
    return bs(mid + 1, r, val);
}

int main() {
    scanf("%d%lld", &n, &t);
    for (int i = 1; i <= n; ++i) scanf("%lld", &a[i]);
    sort(a + 1, a + n + 1);                 // 先排序
    bool f = false;
    for (int i = 1; i <= n; ++i) {
        int p = bs(i + 1, n, t - a[i]);     // 只在右侧找，保证不同位置
        if (p != 0) {
            f = true;
            break;
        }
    }
    puts(f ? "Yes" : "No");
    return 0;
}
