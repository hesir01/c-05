#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、输入只有 4 个数 n m L1 S1，后续供货商由递推公式生成：
   L[i] = ((L[i-1] * 37011 + 10193) % 10000) + 1
   S[i] = ((S[i-1] * 73011 + 24793) % 100) + 1
2、二分答案木头长度 x：x 越大能凑出的根数越少；
3、check(x)：第 i 个供货商有 S[i] 根长度 L[i] 的木头，
   每根能锯出 L[i] / x 根，总根数 = sum(S[i] * (L[i] / x))；
   若 >= m 则可行；
4、在 [1, max(L)] 中找满足 check 的最大 x 并输出。
*/
int n;
long long m, len[10005], cnt[10005], maxlen;

// 检查每根锯成 x 时能否凑出至少 m 根
bool check(long long x) {
    long long total = 0;
    for (int i = 1; i <= n; ++i) {
        total += cnt[i] * (len[i] / x);
        if (total >= m) return true;        // 提前结束
    }
    return total >= m;
}

int main() {
    scanf("%d%lld%lld%lld", &n, &m, &len[1], &cnt[1]);
    for (int i = 2; i <= n; ++i) {
        len[i] = ((len[i - 1] * 37011 + 10193) % 10000) + 1;
        cnt[i] = ((cnt[i - 1] * 73011 + 24793) % 100) + 1;
    }
    for (int i = 1; i <= n; ++i) maxlen = max(maxlen, len[i]);
    long long lo = 1, hi = maxlen, ans = 0;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (check(mid)) {
            ans = mid;                      // 可行，尝试更长
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
