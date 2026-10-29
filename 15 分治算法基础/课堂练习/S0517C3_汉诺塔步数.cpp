/*
 * 题目：汉诺塔步数（S0517C3）
 * 思路：
 * 1. 汉诺塔最少移动步数满足递推：f(n) = 2*f(n-1) + 1，f(1) = 1。
 * 2. 含义：先把上面 n-1 个盘从 A 借助 C 挪到 B（f(n-1) 步），
 *    再把最大盘从 A 挪到 C（1 步），
 *    最后把 n-1 个盘从 B 借助 A 挪到 C（f(n-1) 步）。
 * 3. 通项 f(n) = 2^n - 1，用递归按定义实现（体会分治），n <= 30。
 * 4. n=30 时步数约 10.7 亿，超过 int，必须用 long long。
 */
#include <bits/stdc++.h>
using namespace std;

// 递归求 n 个盘的最少移动步数
long long hanoi(int n) {
    if (n == 1) return 1;           // 递归出口：1 个盘只需 1 步
    return 2 * hanoi(n - 1) + 1;    // 分治：挪走 n-1 个 + 1 步 + 挪回 n-1 个
}

int main() {
    int n;
    cin >> n;
    cout << hanoi(n) << endl;
    return 0;
}
