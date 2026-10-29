/*
 * 题目：走格子（S0522C4）
 * 思路：
 * 1. 经典递推 DP：f[i][j] = f[i-1][j] + f[i][j-1]，边界 f[1][j] = f[i][1] = 1，
 *    本质是杨辉三角的一部分。
 * 2. 结果对 10^9+7 取模；每次加完立刻取模，两个小于模数的数相加用 long long 不会溢出。
 * 3. 空间优化：f[i][*] 只依赖上一行 f[i-1][*] 和本行左边 f[i][j-1]，
 *    用一维滚动数组 f[j] 即可：递推前 f[j] 就是上一行的值，从左到右更新时
 *    f[j-1] 已是本行的新值，正好满足递推式。
 */
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL; // 取模常数
int n, m;          // 网格行数、列数
long long f[2005]; // 滚动数组：f[j] 表示走到第 i 行第 j 列的方案数

int main() {
    scanf("%d %d", &n, &m);
    // 1. 初始化为第一行：f[1][j] = 1
    for (int j = 1; j <= m; j++) f[j] = 1;
    // 2. 从第二行开始逐行递推
    for (int i = 2; i <= n; i++) {
        f[1] = 1; // 每行第一列恒为 1
        for (int j = 2; j <= m; j++) {
            f[j] = (f[j] + f[j - 1]) % MOD; // 上方（旧 f[j]）+ 左方（新 f[j-1]）
        }
    }
    // 3. 输出右下角的方案数
    printf("%lld\n", f[m]);
    return 0;
}
