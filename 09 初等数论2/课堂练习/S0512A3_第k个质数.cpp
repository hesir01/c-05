/*
 * 题目：第k个质数（S0512A3）
 * 思路：
 * 1. 第 k 个质数（k 最大 10000），根据质数定理第 10000 个质数约为 104729。
 * 2. 我们直接用埃氏筛预处理出 2~120000 范围内的所有质数，并依次存入数组 primes。
 * 3. 输入 k 后，直接输出 primes[k-1]（数组下标从 0 开始）。
 * 4. 注意用 long long 处理筛法中 i*i，避免中间计算溢出（虽然本题范围不大，但养成习惯）。
 */
#include <bits/stdc++.h>
using namespace std;

const int N = 120000;            // 略大于 104729，足够容纳前 10000 个质数
bool isPrime[N + 5];
int primes[N + 5];               // 存放质数
int cnt = 0;                     // 质数个数

int main() {
    // 埃氏筛预处理
    for (int i = 2; i <= N; i++) isPrime[i] = true;
    for (int i = 2; i * i <= N; i++) {
        if (isPrime[i]) {
            for (long long j = (long long)i * i; j <= N; j += i) {
                isPrime[(int)j] = false;
            }
        }
    }
    // 把质数按顺序收集进 primes 数组
    for (int i = 2; i <= N; i++) {
        if (isPrime[i]) primes[cnt++] = i;
    }

    int k;
    cin >> k;
    // 第 k 个质数对应下标 k-1
    cout << primes[k - 1] << endl;

    return 0;
}
