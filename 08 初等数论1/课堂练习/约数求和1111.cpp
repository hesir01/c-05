#include <bits/stdc++.h>
using namespace std;
int a, b;
const int MOD = 9901;
long long p[400], e[400];
int k = 0;

// 快速幂：a^b mod MOD
long long powmod(long long x, long long n) {
    long long res = 1;
    x %= MOD;
    while (n > 0) {
        if (n % 2 == 1)
            res = res * x % MOD;
        x = x * x % MOD;
        n /= 2;
    }
    return res;
}
void add(int pp, int c) {

    for (int i = 1; i <= k; i++) {
        // 如果找到了对应的质因子
        if (p[i] == pp) {
            e[i] += c; // 记录一下次数
            return;    // 结束
        }
    }
    // 如果没有的话， 在新的位置
    k++;
    p[k] = pp;
    e[k] = c;
}
int main() {
    cin >> a >> b;

    for (int i = 2; i <= sqrt(a); i++) {
        if (a % i == 0) {
            int c = 0;
            while (a % i == 0) {
                a /= i;
                c++;
            }
            add(i, c);
        }
    }
    if (a > 1)
        add(a, 1);

    for (int i = 1; i <= k; i++) {
        e[i] = e[i] * b;
    }
    long long ans = 1;
    for (int i = 1; i <= k; i++) {
        int sum = 1;
        for(int j = 1; j<= e[i]; j++){
            sum = (sum + powmod(p[i],j) ) % MOD;
        }
        ans = ans * sum % MOD;
    }
    cout << ans;

    return 0;
}
