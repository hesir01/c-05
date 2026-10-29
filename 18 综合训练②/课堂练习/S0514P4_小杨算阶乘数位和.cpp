/*
 * 题目：小杨算阶乘数位和（S0514P4）
 * 思路：
 * 1. 题目要求不写递归，全部用循环实现。
 * 2. 第一步求阶乘：fact 初值为 1，让 i 从 2 循环到 n，每次 fact = fact * i。
 *    n ≤ 15，15! = 1307674368000，超出 int 范围，必须用 long long。
 * 3. 第二步拆数位求和：只要 fact > 0，就取出末位 fact % 10 累加到 sum，
 *    再让 fact = fact / 10 去掉末位，直到 fact 变成 0 为止。
 * 4. 输出 sum 即为 n! 的十进制数位和。
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    // 第一步：循环累乘求 n!
    long long fact = 1;                 // 15! 约 1.3e12，必须 long long
    for (int i = 2; i <= n; i++) {
        fact = fact * i;
    }

    // 第二步：循环取模除十，累加各位数字
    long long sum = 0;
    while (fact > 0) {
        sum = sum + fact % 10;          // 取出当前末位
        fact = fact / 10;               // 去掉当前末位
    }

    cout << sum << endl;
    return 0;
}
