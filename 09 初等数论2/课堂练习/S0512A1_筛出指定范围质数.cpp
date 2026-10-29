/*
 * 题目：筛出指定范围质数（S0512A1）
 * 思路：
 * 1. 用埃氏筛（埃拉托斯特尼筛法）预处理 2~n 的质数表。
 * 2. 开一个 bool 数组 isPrime，初始全部标记为 true（质数）。
 * 3. 从 i=2 开始，若 i 是质数，则把 i*i, i*i+i, i*i+2i, ... 全部标记为合数。
 *    （小于 i*i 的 i 的倍数已被更小的质因子筛过，所以从 i*i 开始即可）
 * 4. 按顺序遍历 2~n，遇到质数就收集起来。
 * 5. 输出时要求最后一个数后不加空格，因此用“首位不加前导空格”的方式逐个输出。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000000 + 5;   // n 最大为 10^6
bool isPrime[MAXN];             // isPrime[i] 为 true 表示 i 是质数

int main() {
    int n;
    cin >> n;

    // 初始化：0 和 1 不是质数，其余先假设是质数
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i <= n; i++) isPrime[i] = true;

    // 埃氏筛核心：只筛到 sqrt(n) 即可
    for (int i = 2; i * i <= n; i++) {
        if (isPrime[i]) {
            // 把 i 的倍数（从 i*i 开始）标记为合数
            for (long long j = (long long)i * i; j <= n; j += i) {
                isPrime[(int)j] = false;
            }
        }
    }

    // 按要求输出：质数之间用空格分隔，最后一个数后不加空格
    bool first = true;
    for (int i = 2; i <= n; i++) {
        if (isPrime[i]) {
            if (!first) cout << " ";
            cout << i;
            first = false;
        }
    }
    cout << endl;

    return 0;
}
