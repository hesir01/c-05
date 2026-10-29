/* 题目：小杨的硬币贪心检验（S0519P6）
 * 思路：
 * 1. 面值只有 1、5、11 三种，要凑出 n 元并使硬币数最少。
 * 2. 贪心方案：先尽量用 11 元，剩下的尽量用 5 元，最后用 1 元补齐。
 *    greedy = n/11 + (n%11)/5 + (n%11)%5。
 * 3. 最优方案用递推（动态规划）求：
 *    dp[x] 表示凑出 x 元的最少硬币数，dp[0] = 0；
 *    对 x >= 1，dp[x] = 1 + min(dp[x-1], dp[x-5], dp[x-11])（下标合法时才取）。
 *    因为每次都从「已经更小的金额」转移过来，所以从小到大递推即可。
 * 4. 比较 greedy 与 dp[n]：相等说明这一组面值下贪心恰好最优，输出 Yes；否则输出 No。
 * 5. 题目 n 最大 1e5，dp 数组开 1e5+5 即可；硬币数最多 1e5，int 足够。
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const int INF = 1000000000;  // 表示"凑不出"的极大值

int n;                      // 目标金额
int dp[MAXN];               // dp[x]：凑出 x 元的最少硬币数

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n;

    // 第一步：贪心（优先 11，再 5，最后 1）
    int greedy = n / 11;
    int rest = n % 11;
    greedy += rest / 5;
    rest = rest % 5;
    greedy += rest;          // 剩下的 1~4 元全用 1 元硬币

    // 第二步：递推求最优
    dp[0] = 0;
    for (int x = 1; x <= n; ++x) {
        int best = INF;
        if (x >= 1 && dp[x - 1] + 1 < best) best = dp[x - 1] + 1;
        if (x >= 5 && dp[x - 5] + 1 < best) best = dp[x - 5] + 1;
        if (x >= 11 && dp[x - 11] + 1 < best) best = dp[x - 11] + 1;
        dp[x] = best;
    }

    // 第三步：输出并比较
    cout << greedy << "\n";
    cout << dp[n] << "\n";
    if (greedy == dp[n]) {
        cout << "Yes" << "\n";
    } else {
        cout << "No" << "\n";
    }
    return 0;
}
