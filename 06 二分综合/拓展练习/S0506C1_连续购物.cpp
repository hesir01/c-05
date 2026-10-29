#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、先求前缀和 s[i] = p[1] + ... + p[i]（p[i] >= 1，前缀和递增）；
2、从第 l 家带 B 元连买 k 家的花费 = s[l+k-1] - s[l-1]，
   要求花费 <= B 即 s[l+k-1] <= s[l-1] + B；
3、递归二分 up(L, R)：在 s[L..R] 中找第一个 > s[l-1]+B 的位置，
   其左边（到 l-1 为止）都是买得起的；
4、答案 = up(l, n) - l（预算为 0 或买不起第 1 家时答案为 0）。
*/
int n, q, l;
long long p[100005], s[100005], B, need;

// 递归二分：在 s[L..R] 中找第一个 > need 的位置（都 <= need 时返回 R+1）
int up(int L, int R) {
    if (L > R)
        return L; // 出口
    int mid = (L + R) / 2;
    if (s[mid] > need)
        return up(L, mid - 1);
    return up(mid + 1, R);
}

int main() {
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i) {
        scanf("%lld", &p[i]);
        s[i] = s[i - 1] + p[i]; // 前缀和
    }
    while (q--) {
        scanf("%d%lld", &l, &B);
        need = s[l - 1] + B; // 允许的前缀和上限
        printf("%d\n", up(l, n) - l);
    }
    return 0;
}
