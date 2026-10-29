/*
 * 题目：互质伙伴（S0514C5）
 * 思路：
 * 1. 编号 i 从 1 到 n 逐个判断：若 gcd(i, m) == 1，i 就是 m 的互质伙伴。
 * 2. gcd 用欧几里得算法（辗转相除法）的递归写法：
 *    边界 gcd(a, 0) = a；否则 gcd(a, b) = gcd(b, a % b)。
 * 3. 统计人数 cnt（每找到一个就加 1），并累加编号之和 sum。
 *    n 最大 1e6，编号之和最坏约 5e11，超过 int 范围，sum 必须用 long long。
 * 4. 输出 cnt 与 sum。
 */
#include <bits/stdc++.h>
using namespace std;

/*
 * 欧几里得算法：递归求 a 与 b 的最大公约数
 */
int gcdRec(int a, int b) {
    if (b == 0) return a;           // 递归边界：除尽了
    return gcdRec(b, a % b);        // 继续用 (b, a % b) 求
}

int main() {
    int n, m;
    cin >> n >> m;

    int cnt = 0;                    // 互质伙伴的人数
    long long sum = 0;              // 互质伙伴的编号之和，会超 int

    for (int i = 1; i <= n; i++) {
        if (gcdRec(i, m) == 1) {    // 最大公约数为 1 即互质
            cnt = cnt + 1;
            sum = sum + i;
        }
    }

    cout << cnt << " " << sum << endl;
    return 0;
}
