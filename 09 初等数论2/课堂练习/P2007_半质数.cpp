/*
 * 题目：半质数（P2007）
 * 思路：
 * 1. 半质数定义：能恰好分解成两个质数乘积的数（两个质数可相同），即质因子个数（计重数）恰好为 2。
 *    例如 4=2*2、15=3*5 是半质数；12=2*2*3 不是（质因子个数 3）。
 * 2. 数据范围 E < 5000000，先用筛法预处理 1~E 每个数的最小质因数 spf[i]。
 * 3. 用 spf 递推每个数的质因子个数（计重数）：cnt[i] = cnt[i / spf[i]] + 1。
 * 4. 标记 isSemi[i] = (cnt[i] == 2)，并用前缀和 pre[i] 记录 1~i 中半质数的个数。
 * 5. 对每个询问 [S, E]，答案 = pre[E] - pre[S-1]。
 * 6. 全程用 long long 处理筛法中的 i*i 等乘法，防止溢出（虽然本题 E<5e6 不大，但保持习惯）。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXE = 5000000 + 5;    // E < 5000000
int spf[MAXE];                    // spf[i]：i 的最小质因数，0 表示尚未确定
int cnt[MAXE];                    // cnt[i]：i 的质因子个数（计重数）
int pre[MAXE];                    // pre[i]：1~i 中半质数的前缀和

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

    // 2. 递推质因子个数（计重数），并标记半质数、计算前缀和
    for (int i = 2; i <= E; i++) {
        cnt[i] = cnt[i / spf[i]] + 1;
        int isSemi = (cnt[i] == 2) ? 1 : 0;
        pre[i] = pre[i - 1] + isSemi;
    }

    // 3. 输出区间 [S, E] 内半质数个数
    cout << pre[E] - pre[S - 1] << endl;

    return 0;
}
