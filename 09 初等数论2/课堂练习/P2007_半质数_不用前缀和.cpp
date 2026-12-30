/*
 * 题目：半质数（P2007）· 不用前缀和版本（原版见 P2007_半质数.cpp）
 * 思路：
 * 1. 半质数定义：能恰好分解成两个质数乘积的数（两个质数可相同），即质因子个数（计重数）恰好为 2。
 *    例如 4=2*2、15=3*5 是半质数；12=2*2*3 不是（质因子个数 3）。
 * 2. 数据范围 E < 5000000，先用筛法预处理 1~E 每个数的最小质因数 spf[i]。
 * 3. 用 spf 递推每个数的质因子个数（计重数）：cnt[i] = cnt[i / spf[i]] + 1。
 * 4. 本题只询问一次 [S, E]，不必另开 pre 数组抄账本：算 cnt 的同时，
 *    遇到 i >= S 且 cnt[i] == 2 就累加答案，最后直接输出。
 *    省下 int pre[5000005] 约 20MB；代价是回答时要从 S 数到 E（最多 500 万次简单判断）。
 *    若题目改成多组询问，应换回带前缀和的版本，否则每段都要重数一遍。
 * 5. 筛法内层用 long long 递增 j，防止 j += i 越界（虽然本题 E<5e6 不大，但保持习惯）。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXE = 5000000 + 5;    // E < 5000000
int spf[MAXE];                    // spf[i]：i 的最小质因数，0 表示尚未确定
int cnt[MAXE];                    // cnt[i]：i 的质因子个数（计重数）

int main() {
    int S, E;
    cin >> S >> E;

    // 1. 预处理最小质因数 spf
    for (int i = 2; i <= E; i++) {
        if (spf[i] == 0) {       // i 是质数
            spf[i] = i;
            // i的倍数的最小质因数都是i
            for (long long j = (long long)i; j <= E; j += i) {
                if (spf[(int)j] == 0) spf[(int)j] = i;
            }
        }
    }

    // 2. 递推质因子个数（计重数），边算边数 [S, E] 里的半质数 ， 天然有 cnt[1] = 0 , 1的质因数为 0 
    int ans = 0;
    for (int i = 2; i <= E; i++) {
        cnt[i] = cnt[i / spf[i]] + 1;
        if (i >= S && cnt[i] == 2) ans++;
    }

    // 3. 输出答案
    cout << ans << endl;

    return 0;
}
