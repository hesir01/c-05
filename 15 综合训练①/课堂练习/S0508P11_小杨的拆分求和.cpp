/*
 * 题目：小杨的拆分求和（S0508P11）
 * 思路：
 * 1. 按定义递归：f(0) = 0；f(n) = n + f(n / 2)（n >= 1，整数除法）。
 * 2. 每次调用 n 至少减半，递归深度只有约 log2(1e12) ≈ 40 层，不会爆栈。
 * 3. n 最大 1e12，求和结果可能超过 int，全程用 long long。
 * 4. 用递归实现（题目要求），写一个 long long 返回值的函数。
 */
#include <bits/stdc++.h>
using namespace std;

// 递归求 f(n)：f(0)=0，f(n)=n+f(n/2)
long long f(long long n) {
    if (n == 0) return 0;       // 递归出口
    return n + f(n / 2);        // 每次规模减半
}

int main() {
    long long n;
    cin >> n;
    cout << f(n) << endl;
    return 0;
}
