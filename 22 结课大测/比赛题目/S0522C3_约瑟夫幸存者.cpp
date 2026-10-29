/*
 * 题目：约瑟夫幸存者（S0522C3）
 * 思路：
 * 1. n 高达十万，直接模拟每轮报数太慢，用约瑟夫环递推公式。
 * 2. 设 f(i) 表示 i 个人时报数规则下最后幸存者的编号（0 起编号）：
 *    f(1) = 0；f(i) = (f(i-1) + m) mod i。
 *    含义：i 个人出局一人后规模变 i-1 的子问题，映射回 i 人编号需整体加 m 再对 i 取模。
 * 3. 从 i=2 递推到 i=n，答案为 f(n) + 1（转回 1 起编号）。
 */
#include <bits/stdc++.h>
using namespace std;

long long n, m; // n 个人，报到 m 出局
long long f;    // 递推值（滚动变量，f 始终表示当前人数下的幸存者 0 起编号）

int main() {
    scanf("%lld %lld", &n, &m);
    f = 0; // 1. 边界：f(1) = 0
    // 2. 从 2 个人递推到 n 个人
    for (long long i = 2; i <= n; i++) {
        f = (f + m) % i;
    }
    // 3. 转回 1 起编号输出
    printf("%lld\n", f + 1);
    return 0;
}
