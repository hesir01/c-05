/*
 * 题目：幂运算（S0516C7）
 * 思路：
 * 1. 求 a^b 的精确值（2 <= a <= 9，0 <= b <= 500），9^500 约 477 位，用高精度。
 * 2. 从 1 开始连乘 b 次「高精度乘小整数 a」：
 *    每一位乘 a 加进位，本位取 t%10，进位为 t/a 继续往高位填。
 * 3. b = 0 时结果为 1。
 * 4. 第一行输出 a^b，第二行输出它的数位和（各位数字之和）。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXD = 600;  // 9^500 约 477 位，开 600 足够
int num[MAXD];         // 逆序存储：num[0] 是个位
int len = 1;           // 当前位数
// 程序的入口
int main() {
    int a, b;
    cin >> a >> b;

    num[0] = 1;                      // 初始结果 1
    for (int t = 1; t <= b; t++) {   // 连乘 b 次 a
        int carry = 0;
        for (int j = 0; j < len; j++) {
            int x = num[j] * a + carry;
            num[j] = x % 10;
            carry = x / 10;
        }
        while (carry > 0) {
            num[len++] = carry % 10;
            carry /= 10;
        }
    }

    // 倒序输出 a^b，同时累加数位和
    long long digSum = 0;
    for (int i = len - 1; i >= 0; i--) {
        cout << num[i];
        digSum += num[i];
    }
    cout << endl;
    cout << digSum << endl;          // 数位和
    return 0;
}
