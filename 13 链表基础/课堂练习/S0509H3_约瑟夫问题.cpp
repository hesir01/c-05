/*
 * 题目：约瑟夫问题（S0509H3）
 * 思路：
 * 1. n 个人围成圈，每数到第 k 个人淘汰，求最后剩下的人。
 *    若用链表模拟，n 可达 1e6，每次报数还要走 k 步，容易超时、也吃内存。
 * 2. 用数学递推（约瑟夫递推公式）：
 *    设 f(i) 表示 i 个人时最后剩下的人的下标（从 0 开始编号），则
 *      f(1) = 0
 *      f(i) = (f(i-1) + k) % i    （i 从 2 到 n）
 *    答案 = f(n) + 1（换成 1 开始编号）。
 * 3. 递推只用一个变量，时间 O(n)、空间 O(1)。
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, k;
    cin >> n >> k;

    int f = 0;                    // f(1) = 0（0 基编号）
    for (int i = 2; i <= n; i++) {
        f = (f + k) % i;          // 递推：f(i) = (f(i-1) + k) % i
    }

    cout << f + 1 << '\n';        // 换成 1 基编号输出
    return 0;
}
