// 思路：
// 1. 求 A^B 的所有约数之和，对 9901 取模。
// 2. 先把 A 分解质因数：A = p1^e1 * p2^e2 * ...
//    则 A^B = p1^(e1*B) * p2^(e2*B) * ...
// 3. 约数和公式：sum = ∏ (1 + pi + ... + pi^(ei*B))，每个因式对 9901 取模。
// 4. 等比数列求和用快速幂 + 费马小定理求逆，避免逐项乘（指数可能很大）；
//    当 pi ≡ 1 (mod 9901) 时退化为 (指数+1)。
// 5. 特判：A==0 时输出 0；A==1 或 B==0 时约数和为 1。

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 9901;

// 快速幂：a^b mod MOD
long long powmod(long long a, long long b) {
    long long res = 1 % MOD;
    a %= MOD;
    while (b > 0) {
        if (b % 2 == 1)
            res = (res * a) % MOD;
        a = (a * a) % MOD;
        b /= 2;
    }
    return res;
}




// 计算 1 + p + p^2 + ... + p^k  (mod 9901)     = p^(k+1) -1   /  p-1
long long geo(long long p, long long k) {
    p %= MOD;
    if (p == 1)
        return (k + 1) % MOD; // p ≡ 1 时退化为项数
    long long num = (powmod(p, k + 1) - 1 + MOD) % MOD;
    // 求 p-1 在模 MOD 下的逆元（MOD 为素数，用费马小定理）
    // 除以  p-1, 可以转为乘以 （p-1)^(MOD-2)
    long long den = powmod(p-1, MOD - 2);
    return (num * den) % MOD;
}

// 把质因子 p（指数 e）累加到表中
long long prime[400];
long long expo[400];
int cnt = 0;

void add(long long p, long long e) {
    for (int i = 0; i < cnt; i++) {
        if (prime[i] == p) {
            expo[i] += e;
            return;
        }
    }
    prime[cnt] = p;
    expo[cnt] = e;
    cnt++;
}

int main() {
    long long A, B;
    cin >> A >> B;

    if (A == 0) {
        cout << 0 << endl;
        return 0;
    }

    // 分解 A 的质因数
    long long x = A;
    for (long long d = 2; d * d <= x;) {
        if (x % d == 0) {
            long long e = 0;
            while (x % d == 0) {
                x /= d;
                e++;
            }
            add(d, e);
        } else {
            d++;
        }
    }
    if (x > 1)
        add(x, 1);

    // 约数和
    long long ans = 1;
    for (int i = 0; i < cnt; i++) {
        long long k = expo[i] * B; // A^B 中指数是 e*B
        ans = (ans * geo(prime[i], k)) % MOD;
    }

    cout << ans << endl;

    return 0;
}
