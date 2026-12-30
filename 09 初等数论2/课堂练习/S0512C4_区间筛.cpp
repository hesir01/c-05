/*
 * 题目：区间筛（S0512C4）
 * 思路：
 * 1. 题目给定区间 [l, r]，其中 l、r 可达 10^12，但区间长度 r-l <= 10^6。
 *    直接对 [l, r]
 * 用普通筛法会因范围过大而开不下数组，因此用“区间筛（分段筛）”。
 * 2. 先用普通埃氏筛筛出 2~sqrt(r) 内的所有质数（base primes），这些质数足以筛掉
 * [l,r] 中的合数。
 * 3. 开一个长度为 (r-l+1) 的 bool 数组 seg，初始全部当作质数（true）。
 * 4. 对每个 base 质数 p，把区间 [l, r] 内 p 的倍数标记为合数：
 *      起点 start = max(p*p, ceil(l/p)*p)，从 start 开始以 p 为步长标记。
 * 5. 特判：若 l == 1，则数字 1 不是质数，要把 seg 中对应 1 的位置标记为合数。
 * 6. 最后统计 seg 中仍为 true 的个数即为区间质数个数。
 * 7. 全程使用 long long 处理 l、r 及乘法，避免 10^12 级别溢出。
 */
#include <bits/stdc++.h>
using namespace std;

const int SQRT_MAX = 1000000 + 5; // sqrt(10^12) = 10^6
bool basePrime[SQRT_MAX];         // 基础筛：2~sqrt(r) 的质数表
long long seg[1000005]; // 区间筛标记数组，seg[i] 对应数字 l+i（用 long long
                        // 存储更直观）

int main() {
    long long l, r;
    cin >> l >> r;

    // 1. 普通埃氏筛：筛出 2~sqrt(r) 的基础质数
    int sr = (int)sqrt((double)r) + 1;
    for (int i = 2; i <= sr; i++)
        basePrime[i] = true;
    for (int i = 2; i * i <= sr; i++) {
        if (basePrime[i]) {
            for (long long j = (long long)i * i; j <= sr; j += i) {
                basePrime[(int)j] = false;
            }
        }
    }

    // 2. 初始化区间标记：默认都是质数
    long long len = r - l + 1;
    for (long long i = 0; i < len; i++)
        seg[i] = 1;

    // 3. 特判数字 1（l==1 时，seg[0] 表示数字 1，不是质数）
    if (l == 1)
        seg[0] = 0;

    // 4. 用每个 base 质数去筛区间 [l, r]
    for (int p = 2; p <= sr; p++) {
        if (!basePrime[p])
            continue;
        // 找到 >= l 的第一个 p 的倍数
        long long start = ((l + p - 1) / p) * p;
        if (start < (long long)p * p)
            start = (long long)p * p; // 优化：从 p*p 起
        for (long long j = start; j <= r; j += p) {
            seg[j - l] = 0; // j 是合数
        }
    }

    // 5. 统计区间质数个数
    long long ans = 0;
    for (long long i = 0; i < len; i++)
        ans += seg[i];
    cout << ans << endl;

    return 0;
}
