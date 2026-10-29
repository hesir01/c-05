#include <bits/stdc++.h>
using namespace std;

// 思路：
// 1. 把 n 做质因数分解：n = p1^a1 * p2^a2 * ... * pk^ak。
// 2. 根据因数个数公式，正因数个数 = (a1+1) * (a2+1) * ... * (ak+1)。
// 3. 用试除法分解 n（n <= 10^9，sqrt(n) <= 31623），每找到一个质因子 p，
//    统计其次数 cnt，并令结果乘上 (cnt + 1)。
// 4. 最后若 n > 1，说明剩下一个大于 sqrt(原n) 的大质因子，次数 1，再乘 2。

int main() {
    long long n;
    cin >> n;
    long long ans = 1;
    for (long long i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            int cnt = 0;
            while (n % i == 0) {
                n /= i;
                cnt++;
            }
            ans *= (cnt + 1);
        }
    }
    if (n > 1) ans *= 2; // 剩余质因子，次数为 1
    cout << ans << endl;
    return 0;
}
