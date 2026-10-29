/*
 * 题目：回文质数（S0521P3）
 * 思路：
 * 1. 同时是回文数和质数的数叫回文质数。
 * 2. b <= 1e6，先用埃氏筛筛出 2~1e6 的所有质数（isPrime 数组）。
 * 3. 回文判定：把数字反转（不断 %10 取位、*10 累加），反转后等于原数即回文。
 * 4. 遍历 [a, b]，同时满足质数和回文就计数。注意 1 不是质数。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXB = 1000000;
bool isPrime[MAXB + 5];  // isPrime[i]：i 是否为质数

int main() {
    long long a, b;
    cin >> a >> b;

    // 1. 埃氏筛：2~b 全部筛出质数
    for (int i = 2; i <= MAXB; i++) isPrime[i] = true;
    for (int i = 2; (long long)i * i <= MAXB; i++) {
        if (isPrime[i]) {
            for (long long j = (long long)i * i; j <= MAXB; j += i) {
                isPrime[j] = false;
            }
        }
    }

    // 2. 遍历区间，统计回文质数个数
    long long cnt = 0;
    for (long long x = a; x <= b; x++) {
        if (!isPrime[x]) continue;      // 先看质数（筛数组快）
        // 回文判定：反转 x
        long long rev = 0, t = x;
        while (t > 0) {
            rev = rev * 10 + t % 10;
            t /= 10;
        }
        if (rev == x) cnt++;            // 反转后相等即回文
    }

    cout << cnt << endl;
    return 0;
}
