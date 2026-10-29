/*
 * 题目：小杨的禁循环作业（S0514P5）
 * 思路：
 * 1. 题目规定程序里不许出现任何 for / while 循环，所以两件事都用递归完成。
 * 2. 求斐波那契第 n 项 fib(n)：
 *    边界：n == 1 或 n == 2 时返回 1；
 *    否则 fib(n) = fib(n-1) + fib(n-2)。
 *    纯递归会重复计算大量子问题（指数级），因此开一个记忆数组 memo[]，
 *    算过的结果直接存起来复用，这样递归深度是 n，每项只算一次。
 * 3. 求最大公约数 gcd(a, b)：
 *    边界：b == 0 时返回 a；
 *    否则 gcd(a, b) = gcd(b, a % b)（辗转相除）。
 * 4. 依次输出 fib(n) 与 gcd(n, m)。
 */
#include <bits/stdc++.h>
using namespace std;

long long memo[35];                     // 记忆数组，memo[i] 存 fib(i)，0 表示还没算过

/*
 * 递归求斐波那契第 n 项，带记忆化
 */
long long fib(int n) {
    if (n == 1 || n == 2) return 1;     // 递归边界：前两项都是 1
    if (memo[n] != 0) return memo[n];   // 算过就直接用
    memo[n] = fib(n - 1) + fib(n - 2);  // 递归求前两项再相加
    return memo[n];
}

/*
 * 递归求 a 与 b 的最大公约数（辗转相除法）
 */
long long gcdRec(long long a, long long b) {
    if (b == 0) return a;               // 递归边界：除尽了，答案就是 a
    return gcdRec(b, a % b);            // 否则把 (b, a % b) 交给下一层
}

int main() {
    int n;
    long long m;
    cin >> n >> m;

    cout << fib(n) << " " << gcdRec(n, m) << endl;
    return 0;
}
