/*
 * 题目：阶乘研究报告（S0516C4）
 * 思路：
 * 1. 报告两项内容：n! 的十进制位数、n! 末尾连续 0 的个数。
 * 2. 先用「高精度乘小整数」算出 n!（n <= 2000，约 5736 位）：
 *    数组逆序存储，每一位乘 i 加进位，进位继续填高位。
 * 3. 位数 = 数组当前长度 len（注意：若结果为 0 则特殊情况，本题 n>=1 不会出现）。
 * 4. 末尾 0 的个数 = 从个位（下标 0）开始数连续的 0。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXD = 8005;  // 2000! 约 5736 位，开 8000 足够
int num[MAXD];          // 逆序存储：num[0] 是个位
int len = 1;            // 当前位数

int main() {
    int n;
    cin >> n;

    num[0] = 1;                      // 初始 1
    for (int i = 2; i <= n; i++) {   // 依次乘 2..n 得 n!
        int carry = 0;
        for (int j = 0; j < len; j++) {
            long long t = (long long)num[j] * i + carry;
            num[j] = t % 10;
            carry = t / 10;
        }
        while (carry > 0) {
            num[len++] = carry % 10;
            carry /= 10;
        }
    }

    cout << len << endl;             // 位数

    int zeros = 0;                   // 末尾连续 0 的个数
    while (zeros < len && num[zeros] == 0) zeros++;
    cout << zeros << endl;
    return 0;
}
