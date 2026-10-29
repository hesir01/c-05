/*
 * 题目：平方和公式（S0521P4）
 * 思路：
 * 1. 求 S = 1^2 + 2^2 + ... + n^2，n 可达 1e9，S 约 3e26，远超 long long，用高精度。
 * 2. 公式 S = n(n+1)(2n+1)/6，n(n+1) <= 1e18 可用 long long 精确保存。
 * 3. 把 n(n+1) 逐位拆进高精度数组（个位在前），再「高精度乘整数」乘 (2n+1)，
 *    最后「高精度除小整数」除以 6（从高位除起，余数进位）。
 * 4. 数学上 n(n+1)(2n+1) 一定能被 6 整除，最后余数必为 0。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXD = 40;  // 3e26 约 27 位，开 40 足够
long long d[MAXD];    // 逆序存储：d[0] 是个位
int len = 1;

int main() {
    long long n;
    cin >> n;

    // 1. base = n * (n+1)，long long 精确（<= 1e18）
    long long base = n * (n + 1);

    // 2. 拆进高精度数组
    len = 0;
    if (base == 0) { d[len++] = 0; }
    while (base > 0) {
        d[len++] = base % 10;
        base /= 10;
    }

    // 3. 高精度乘 (2n+1)
    long long mul = 2 * n + 1;
    long long carry = 0;
    for (int i = 0; i < len; i++) {
        long long t = d[i] * mul + carry;  // 每位乘 mul 加进位
        d[i] = t % 10;
        carry = t / 10;
    }
    while (carry > 0) {
        d[len++] = carry % 10;
        carry /= 10;
    }

    // 4. 高精度除以 6（从最高位除起）
    long long remain = 0;
    for (int i = len - 1; i >= 0; i--) {
        long long cur = remain * 10 + d[i];
        d[i] = cur / 6;
        remain = cur % 6;
    }
    while (len > 1 && d[len - 1] == 0) len--;  // 去前导零

    for (int i = len - 1; i >= 0; i--) cout << d[i];  // 倒序输出
    cout << endl;
    return 0;
}
