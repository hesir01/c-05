/* 题目：小杨的包裹谜题（S0519P7）
 * 思路：
 * 1. 只能整箱买，即要凑出 s = a*p + b*q（a、b 为非负整数），问哪些数凑不出来。
 * 2. 用「完全背包 / 递推可达」的思路枚举验证：
 *    设 ok[x] 表示 x 瓶能否凑出，ok[0] = true（一箱都不买就是 0 瓶）。
 *    对 x 从 1 递推到 p*q：如果 x >= p 且 ok[x-p] 成立，或 x >= q 且 ok[x-q] 成立，
 *    那么 ok[x] 成立（相当于在少买一箱的方案上再加一箱）。
 *    因为只加箱子不减少，从小的 x 推到大的 x 一定正确。
 * 3. 只要枚举到 p*q 就够了：数论结论保证超过 p*q-p-q 的数全都能凑出，
 *    而 p*q-p-q < p*q，所以 [1, p*q] 范围足以找出「最大凑不出的数」。
 * 4. 从 p*q 往下找第一个 ok 为假的数，即最大凑不出的瓶数；
 *    再统计 [1, p*q] 中 ok 为假的个数，即凑不出的个数。
 * 5. 最后与公式对照：最大凑不出 = p*q - p - q，个数 = (p-1)*(q-1)/2，
 *    程序枚举结果与公式必然相同（本题只要求输出枚举得到的两个值）。
 * 6. p、q <= 100，p*q <= 1e4，数组开到 1e4+5；p*q 用 int 也不会溢出，
 *    但仍用 long long 承接乘积与后续计算，避免思维上的溢出隐患。
 */

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXS = 100005;    // 开得比 p*q 上限大一些，稳妥

ll p, q;                    // 两种箱子的瓶数（互不相同的质数）
bool ok[MAXS];              // ok[x]：x 瓶能否凑出
ll maxSum;                  // p * q，枚举上界

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> p >> q;
    maxSum = p * q;

    // 第一步：递推标记所有能凑出的瓶数
    for (ll x = 0; x <= maxSum; ++x) ok[x] = false;
    ok[0] = true;
    for (ll x = 1; x <= maxSum; ++x) {
        if (x >= p && ok[x - p]) ok[x] = true;   // 在 x-p 的基础上再买一箱 p 瓶装
        if (x >= q && ok[x - q]) ok[x] = true;   // 在 x-q 的基础上再买一箱 q 瓶装
    }

    // 第二步：找最大凑不出的瓶数
    ll maxCannot = 0;
    for (ll x = maxSum; x >= 1; --x) {
        if (!ok[x]) {
            maxCannot = x;
            break;
        }
    }

    // 第三步：统计 [1, maxSum] 内凑不出的个数
    ll cntCannot = 0;
    for (ll x = 1; x <= maxSum; ++x) {
        if (!ok[x]) cntCannot++;
    }

    cout << maxCannot << "\n";
    cout << cntCannot << "\n";
    return 0;
}
