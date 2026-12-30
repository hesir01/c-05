/*
 * 题目：最大公因数（GESP202506C5T4）
 * 思路：
 * 1. 对每组询问求 gcd(a1+i, a2+i, ..., an+i)，其中 i = 1, 2, ..., q（第 i 组询问直接取 i）。
 * 2. 关键性质：gcd(a1+i, a2+i, ..., an+i) = gcd(a1+i, a2-a1, a3-a1, ..., an-a1)。
 *    原因：任何公约数 d 必整除任意两数之差（与 i 无关），
 *          所以 d 整除 D = gcd(a2-a1, a3-a1, ..., an-a1)，且 d 整除 a1+i。
 * 3. 因此预处理差值集合的最大公约数 D，每组询问答案 = gcd(a1+i, D)。
 * 4. n = 1 时 D = 0，gcd(a1+i, 0) = a1+i，公式依然成立。
 * 5. a_i <= 1000，i <= 1e5，a1+i 不会溢出 int，但用 long long 更稳。
 */
#include <bits/stdc++.h>
using namespace std;

long long a[100005];  // 输入的 n 个数

// 欧几里得算法求最大公约数
long long gcd2(long long x, long long y) {
    if (y == 0) return x < 0 ? -x : x;
    return gcd2(y, x % y);
}

int main() {
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> a[i];

    // 1. 预处理所有差值 a[j]-a[1] 的最大公约数 D
    long long D = 0;  // gcd(x, 0) = x，作为初值恰好合适
    for (int j = 2; j <= n; j++) {
        long long d = a[j] - a[1];
        if (d < 0) d = -d;      // 取绝对值
        D = gcd2(D, d);
    }

    // 2. 第 i 组询问（i = 1..q）：答案 = gcd(a[1] + i, D)
    for (long long i = 1; i <= q; i++) {
        cout << gcd2(a[1] + i, D) << endl;
    }

    return 0;
}
