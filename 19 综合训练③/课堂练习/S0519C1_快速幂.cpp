/* 题目：快速幂（S0519C1）
 * 思路：
 * 1. 要求 a^b mod p，b 最大 1e12，逐次相乘要 1e12 步，绝对超时。
 * 2. 用倍增（分治）思想，把指数二进制拆分：
 *    a^b = (a^(b/2))^2（b 为偶数）；a^b = a * a^(b-1)（b 为奇数）。
 *    每递归/循环一次指数减半，只需 O(log b) ≈ 40 步。
 * 3. 迭代写法更快更省空间：维护底数 base 与答案 ans，
 *    当 b 的二进制最低位为 1 时把 base 乘进 ans；
 *    然后 base 自乘（相当于指数翻倍），b 右移一位。
 * 4. 每一步乘法都要取模，避免数字变大后溢出。
 *    a < 1e9、p <= 2e9，两者相乘最大约 2e18，小于 long long 上限 9.2e18，
 *    所以用 long long 承接乘法中间结果不会溢出。
 * 5. 特判 b = 0：按定义 a^0 = 1，即输出 1 % p（p = 1 时答案为 0）。
 */

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll a;       // 底数
ll b;       // 指数，可到 1e12
ll p;       // 模数

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> a >> b >> p;

    a = a % p;          // 先把底数压到 [0, p) 内
    ll ans = 1 % p;     // 累乘结果；p = 1 时 1 % 1 = 0 正好正确

    // 二进制拆分指数，逐位倍增
    while (b > 0) {
        if (b % 2 == 1) {
            ans = ans * a % p;      // 这一位为 1，把当前幂乘进答案
        }
        a = a * a % p;              // 底数平方，对应指数翻倍
        b = b / 2;                  // 指数右移一位
    }

    cout << ans << "\n";
    return 0;
}
