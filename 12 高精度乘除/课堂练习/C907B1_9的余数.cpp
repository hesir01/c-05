/*
 * 题目：9的余数（C907B1）
 * 思路：
 * 1. 求 n mod 9，n 的位数可达一百万，显然不能转成整数，用同余性质。
 * 2. 数学依据：(a + b) mod 9 = (a mod 9 + b mod 9) mod 9，
 *    且 10 mod 9 = 1，所以 10^k mod 9 = 1，
 *    因此 n mod 9 = n 的各位数字之和 mod 9。
 * 3. 逐位累加（边读边算也行），最后对 9 取模输出。
 * 4. 有 m 组测试数据，循环处理。
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int m;
    cin >> m;                     // 测试数据组数
    while (m--) {
        string n;
        cin >> n;                 // 大数按字符串读入
        long long s = 0;          // 数位和
        for (int i = 0; i < (int)n.size(); i++) {
            s += n[i] - '0';      // 累加每一位
        }
        cout << s % 9 << endl;    // 数位和 mod 9 就是 n mod 9
    }
    return 0;
}
