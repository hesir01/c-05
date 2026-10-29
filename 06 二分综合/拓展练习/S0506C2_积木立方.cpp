#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、要搭棱长 s 的实心正方体需要 s^3 块积木，求最大的 s 使 s^3 <= n；
2、n 最大 10^18，s 最大 10^6，在 [0, 1000000] 里二分答案；
3、递归函数 bs(L, R)：找第一个 s 使 s*s*s > n，其前一个就是答案；
   出口：L > R 返回 L；
4、输出棱长 s 和放回的积木数 n - s^3。
注意：s^3 可能到 10^18，用 long long 计算防止溢出。
*/
long long n;

// 递归二分：找 [L,R] 中第一个立方 > n 的 s（都不超过时返回 R+1）
int bs(int L, int R) {
    if (L > R)
        return L; // 出口
    int mid = (L + R) / 2;
    if ((long long)mid * mid * mid > n)
        return bs(L, mid - 1);
    return bs(mid + 1, R);
}

int main() {
    scanf("%lld", &n);
    int s = bs(0, 1000000) - 1; // 最后一个立方 <= n 的棱长
    printf("%d %lld\n", s, n - (long long)s * s * s);
    return 0;
}
