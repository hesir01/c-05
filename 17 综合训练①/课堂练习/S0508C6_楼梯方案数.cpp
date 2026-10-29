/*
 * 题目：楼梯方案数（S0508C6）
 * 思路：
 * 1. 这是「爬楼梯」递推问题：f[i] 表示爬到第 i 阶的方案数。
 * 2. 每步可以跨 1~m 阶，所以：
 *      f[i] = f[i-1] + f[i-2] + ... + f[i-m]（越界项视为 0），f[0] = 1。
 * 3. 朴素累加是 O(n*m)，n <= 1e4、m <= 100，最坏 1e6 次，完全够快。
 * 4. 方案数很大，每步对 1e9+7 取模，全程用 long long 防溢出。
 */
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;
long long f[10005];  // f[i]：爬到第 i 阶的方案数（模 1e9+7）

int main() {
    int n, m;
    cin >> n >> m;

    f[0] = 1;  // 站在地面算 1 种方案（递推起点）
    for (int i = 1; i <= n; i++) {
        f[i] = 0;
        // 最后一步跨了 j 阶（1 <= j <= m 且 j <= i）
        for (int j = 1; j <= m && j <= i; j++) {
            f[i] = (f[i] + f[i - j]) % MOD;
        }
    }

    cout << f[n] << endl;
    return 0;
}
