/* 题目：小杨的素数区间（S0519P2）
 * 思路：
 * 1. 询问次数 q 最多 1000，若每次都在 [L,R] 里逐个数判素数，最坏 1000 * 1e6 次，太慢。
 * 2. 先用埃氏筛一次性求出 1 ~ 1e6 内所有素数：isPrime 初值全为真，从 2 开始，
 *    若 i 是素数，就把 i 的所有倍数（从 i*i 起）全部标成合数。
 * 3. 再做两遍前缀预处理，把询问变成 O(1)：
 *    ① preCnt[i]：1 ~ i 中的素数个数，用于求区间个数 preCnt[R] - preCnt[L-1]。
 *    ② lastPrime[i]：不超过 i 的最大素数，用于求区间最大素数。
 * 4. 回答询问：个数 = preCnt[R] - preCnt[L-1]；
 *    若 lastPrime[R] >= L，说明区间里确实有素数，最大素数就是 lastPrime[R]；
 *    否则区间内没有素数，输出 0。
 * 5. 素数个数最多 1e6，int 足够；为稳妥统一用 int 存储、输出。
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXV = 1000000;   // 数值上限

int q;                      // 询问次数
int L, R;                   // 当前询问区间
bool isPrime[MAXV + 5];     // 素数标记
int preCnt[MAXV + 5];       // 前缀素数个数
int lastPrime[MAXV + 5];    // 不超过 i 的最大素数

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // 第一步：埃氏筛
    for (int i = 0; i <= MAXV; ++i) isPrime[i] = true;
    isPrime[0] = false;
    isPrime[1] = false;
    for (int i = 2; i * i <= MAXV; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= MAXV; j += i) {
                isPrime[j] = false;
            }
        }
    }

    // 第二步：前缀素数个数 + 前缀最大素数
    preCnt[0] = 0;
    lastPrime[0] = 0;
    for (int i = 1; i <= MAXV; ++i) {
        preCnt[i] = preCnt[i - 1] + (isPrime[i] ? 1 : 0);
        if (isPrime[i]) {
            lastPrime[i] = i;
        } else {
            lastPrime[i] = lastPrime[i - 1];
        }
    }

    // 第三步：O(1) 回答每次询问
    cin >> q;
    for (int t = 0; t < q; ++t) {
        cin >> L >> R;
        int num = preCnt[R] - preCnt[L - 1];   // 区间内素数个数
        int mx = 0;
        if (lastPrime[R] >= L) {              // 区间内最大的素数
            mx = lastPrime[R];
        }
        cout << num << ' ' << mx << "\n";
    }
    return 0;
}
