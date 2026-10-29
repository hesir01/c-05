/*
 * 题目：哥德巴赫猜想验证（S0512B1）
 * 思路：
 * 1. 哥德巴赫猜想：任何大于 2 的偶数都可以写成两个质数之和。
 * 2. 先用埃氏筛预处理 2~n 的质数表。
 * 3. 从小到大枚举较小的质数 p（从 2 开始），检查 n-p 是否也是质数。
 * 4. 找到第一组满足条件的 (p, n-p) 即输出并结束（p <= q 自然满足）。
 * 5. 由哥德巴赫猜想，必然能找到，且从小到大枚举 p 得到的就是第一组解。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100000 + 5;     // n 最大为 10^5
bool isPrime[MAXN];

int main() {
    int n;
    cin >> n;

    // 埃氏筛
    for (int i = 2; i <= n; i++) isPrime[i] = true;
    for (int i = 2; i * i <= n; i++) {
        if (isPrime[i]) {
            for (long long j = (long long)i * i; j <= n; j += i) {
                isPrime[(int)j] = false;
            }
        }
    }

    // 枚举较小的质数 p，找第一组解
    for (int p = 2; p <= n / 2; p++) {
        if (isPrime[p] && isPrime[n - p]) {
            cout << p << " " << n - p << endl;
            break;
        }
    }

    return 0;
}
