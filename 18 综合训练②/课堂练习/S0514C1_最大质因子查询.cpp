/*
 * 题目：最大质因子查询（S0514C1）
 * 思路：
 * 1. 数据范围 x ≤ 1e6、询问 q ≤ 1e5，逐个试除会太慢，采用「最小质因子」筛法预处理。
 * 2. 筛法求最小质因子 spf[]：
 *    对每个未处理过的数 i（spf[i] == 0），把它的所有倍数 j 中「还没有 spf」的赋成 i。
 *    因为 i 从小到大枚举，第一次给 j 赋值的一定是 j 的最小质因子。
 * 3. 对每次询问 x，借助 spf 快速分解：
 *    反复取 d = spf[x]，d 就是当前 x 的一个质因子，同时用 d 更新答案 ans；
 *    然后让 x 一直除以 d，直到除不尽为止，再继续分解剩下的部分。
 *    因为 spf 直接给的是最小质因子，整个过程是 O(log x)，非常快。
 * 4. 分解结束时 ans 就是 x 的最大质因子（x 本身是质数时 spf[x] == x，答案即 x）。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXV = 1000005;       // 值域上限 1e6
int spf[MAXV];                  // spf[i] 表示 i 的最小质因子，0 表示还没筛到

int main() {
    // 筛法预处理 2..1e6 内每个数的最小质因子
    for (int i = 2; i < MAXV; i++) {
        if (spf[i] == 0) {              // i 是素数（没被更小的素数筛到过）
            for (int j = i; j < MAXV; j = j + i) {
                if (spf[j] == 0) spf[j] = i;   // 只写第一次，保证是最小质因子
            }
        }
    }

    int q;
    cin >> q;
    while (q--) {
        int x;
        cin >> x;
        int ans = 1;                    // 记录目前见到的最大质因子
        while (x > 1) {
            int d = spf[x];             // 取出当前最小质因子
            if (d > ans) ans = d;       // 更新最大质因子
            while (x % d == 0) {        // 把质因子 d 全部除干净
                x = x / d;
            }
        }
        cout << ans << endl;
    }
    return 0;
}
