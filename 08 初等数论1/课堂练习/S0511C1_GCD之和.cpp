// 思路：
// 1. 读入正整数 n。
// 2. 依次计算 i = 1, 2, ..., n 与 n 的最大公约数 gcd(i, n)。
// 3. 把所有 gcd(i, n) 累加起来即为答案。
// 4. 结果可能很大，用 long long 存储；n <= 10^6，逐个求 gcd 可过。

#include <bits/stdc++.h>
using namespace std;

// 欧几里得算法求最大公约数
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    long long n;
    cin >> n;

    long long sum = 0;  // 答案累加
    for (long long i = 1; i <= n; i++) {
        sum += gcd(i, n);
    }

    cout << sum << endl;

    return 0;
}
