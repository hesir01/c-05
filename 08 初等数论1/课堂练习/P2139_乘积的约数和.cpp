// 思路：
// 1. 与"乘积的约数个数"一样，先把所有数分解质因数并累加指数，
//    得到乘积 = p1^e1 * p2^e2 * ...
// 2. 约数和公式：sum = (p1^0+p1^1+...+p1^e1) * (p2^0+p2^1+...+p2^e2) * ...
//    每一项是一个等比数列求和，逐次相乘，结果对 1e9+7 取模。
// 3. 为避免除法（取模下求逆可能失效），这里用循环累加等比数列：
//    对指数 e，从 1 开始反复乘 p 并累加，共 e 次。
// 4. 数据范围：n<=100，每个数<=2e9。

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long prime[400];
long long ex[400];
int cnt = 0;
//
void add(long long p, long long e) {
    // 找到对应位置，将其累加起来
    for (int i = 0; i < cnt; i++) {
        if (prime[i] == p) {
            // 个数+e
            ex[i] += e;
            return;
        }
    }
    // 如果没有出现，就在新建一个位置 存起来
    prime[cnt] = p;
    ex[cnt] = e;
    cnt++;
}

int main() {
    int n;
    cin >> n;

    for (int k = 0; k < n; k++) {
        long long x;
        cin >> x;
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
    }

    // 约数和 = 连乘 (1 + p + ... + p^e)
    long long ans = 1;
    for (int i = 0; i < cnt; i++) {
        
        long long p = prime[i] % MOD;
        long long term = 1; // 当前 p^k
        long long s = 1;    // 等比数列前缀和，从 k=0 开始
        for (long long k = 1; k <= ex[i]; k++) {
            term = (term * p) % MOD;
            s = (s + term) % MOD;
        }
        ans = (ans * s) % MOD;
    }

    cout << ans << endl;

    return 0;
}
