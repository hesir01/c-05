/*
 * 题目：货架分编号（S0516C1）
 * 思路：
 * 1. 大数 a（最多 1000 位）除以小整数 b（<= 1e9），求商和余数。
 * 2. 高精度除法从最高位除起：
 *    cur = 余数 * 10 + 当前位；商的这一位 = cur / b；新余数 = cur % b。
 * 3. 商按顺序存下来，最后去掉前导零（若商为 0 则输出 0）。
 * 4. cur 最大约 余数(1e9) * 10 + 9，用 long long 防溢出。
 */
#include <bits/stdc++.h>
using namespace std;

string sa;        // 大数 a 的字符串形式
int quo[1005];    // 商的每一位（从高位到低位）
long long b;      // 除数

int main() {
    cin >> sa >> b;

    long long remain = 0;  // 当前余数
    int qlen = 0;          // 商的位数
    for (int i = 0; i < (int)sa.size(); i++) {
        long long cur = remain * 10 + (sa[i] - '0');  // 余数进位加当前位
        quo[qlen++] = cur / b;                        // 商的这一位
        remain = cur % b;                             // 新余数
    }

    // 去掉商的前导零（至少保留一位）
    int st = 0;
    while (st < qlen - 1 && quo[st] == 0) st++;

    for (int i = st; i < qlen; i++) cout << quo[i];  // 输出商
    cout << endl;
    cout << remain << endl;                           // 输出余数
    return 0;
}
