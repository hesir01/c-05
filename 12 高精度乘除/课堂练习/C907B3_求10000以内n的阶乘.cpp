/*
 * 题目：求10000以内n的阶乘（C907B3）
 * 思路：
 * 1. n 最大 10000，10000! 约有 35660 位，远超 long long，必须高精度。
 * 2. 用数组 num[] 按个位在前的逆序存储大整数，len 记录当前位数。
 * 3. 初始结果为 1；从 2 到 n 逐个「高精度乘小整数」：
 *    每一位先乘 i 再加进位，本位取 t%10，进位为 t/10；
 *    循环结束后若还有进位，继续往高位填。
 * 4. 最后从最高位到个位倒序输出。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXD = 40005;  // 10000! 约 35660 位，开 40000 足够
int num[MAXD];           // 逆序存储：num[0] 是个位
int len = 1;             // 当前位数

int main() {
    int n;
    cin >> n;

    num[0] = 1;                      // 初始结果为 1（0! = 1! = 1）
    for (int i = 2; i <= n; i++) {   // 依次乘 2, 3, ..., n
        int carry = 0;               // 进位
        for (int j = 0; j < len; j++) {
            long long t = (long long)num[j] * i + carry;  // 本位乘 i 加进位
            num[j] = t % 10;         // 本位结果
            carry = t / 10;          // 新进位
        }
        while (carry > 0) {          // 剩余进位填入高位
            num[len++] = carry % 10;
            carry /= 10;
        }
    }

    for (int i = len - 1; i >= 0; i--) cout << num[i];  // 倒序输出
    cout << endl;
    return 0;
}
