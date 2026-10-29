/*
 * 题目：阶乘之和NOIP1998（C907B4）
 * 思路：
 * 1. 求 S = 1! + 2! + 3! + ... + n!（n <= 50），50! 已超过 long long，用高精度。
 * 2. 不必每次重算阶乘：用 fact 保存当前 i!，每轮 i 从 1 到 n：
 *    - fact 乘以 i 得到 i!（高精度乘小整数）；
 *    - 把 fact 加到答案 sum 上（高精度加法）。
 * 3. 两个高精度数都用个位在前的数组存储，最后倒序输出。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXD = 105;    // 50! 约 65 位，开 105 足够
int fact[MAXD], flen;    // 当前阶乘 i!（逆序存储）
int sum[MAXD], slen;     // 累加和（逆序存储）

int main() {
    int n;
    cin >> n;

    // 初始化：fact = 1（表示 1!，下面从 i=1 开始乘），sum = 0
    fact[0] = 1; flen = 1;
    slen = 1; sum[0] = 0;

    for (int i = 1; i <= n; i++) {
        // 1. fact 乘 i，得到 i!
        int carry = 0;
        for (int j = 0; j < flen; j++) {
            long long t = (long long)fact[j] * i + carry;
            fact[j] = t % 10;
            carry = t / 10;
        }
        while (carry > 0) {
            fact[flen++] = carry % 10;
            carry /= 10;
        }
        // 2. sum 加上 fact（高精度加法）
        int mx = max(slen, flen);
        int c = 0;  // 进位
        for (int j = 0; j < mx; j++) {
            int t = (j < slen ? sum[j] : 0) + (j < flen ? fact[j] : 0) + c;
            sum[j] = t % 10;
            c = t / 10;
        }
        slen = mx;
        while (c > 0) {
            sum[slen++] = c % 10;
            c /= 10;
        }
    }

    for (int i = slen - 1; i >= 0; i--) cout << sum[i];  // 倒序输出
    cout << endl;
    return 0;
}
