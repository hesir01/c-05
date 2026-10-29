/* 题目：小杨统计因子（S0519P1）
 * 思路：
 * 1. 如果对每个询问的数都从 1 试到它本身去数因子，n 最大 1e5、数最大 1e6，
 *    最坏要 1e11 次运算，必然超时，所以换一个角度：反过来枚举「因子」。
 * 2. 筛法思想：开一个计数数组 cnt[x]，表示 x 有多少个因子。
 * 3. 外层枚举 d = 1 ~ 1e6 当作因子，内层让 j 走遍 d 的所有倍数 d, 2d, 3d ...
 *    每遇到一个 j，就说明 d 是 j 的一个因子，于是 cnt[j] 加 1。
 * 4. 每个数是它的因子的倍数，因此「d 的倍数」这一路枚举恰好把 d 这个因子登记给了
 *    所有需要它的数，不重不漏。
 * 5. 总运算量约 1e6 * (1 + 1/2 + 1/3 + ...) ≈ 1.4e7，很快。
 * 6. 预处理完成后，对读入的每个 a[i] 直接输出 cnt[a[i]]，即 O(1) 回答。
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXA = 1000000;   // 数值上限

int n;                      // 数字个数
int a[100005];              // 原始数组
int cnt[MAXA + 5];          // cnt[x]：x 的因子个数

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // 筛法统计因子个数：枚举因子 d，给 d 的所有倍数打一次卡
    for (int d = 1; d <= MAXA; ++d) {
        for (int j = d; j <= MAXA; j += d) {
            cnt[j] = cnt[j] + 1;
        }
    }

    // O(1) 回答每个询问
    for (int i = 0; i < n; ++i) {
        if (i > 0) cout << ' ';
        cout << cnt[a[i]];
    }
    cout << "\n";
    return 0;
}
