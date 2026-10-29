#include <bits/stdc++.h>
using namespace std;

// 思路：
// 1. 把 n 做质因数分解：n = p1^a1 * p2^a2 * ... * pk^ak。
// 2. 因数之和公式：
//    S = (1 + p1 + p1^2 + ... + p1^a1) * ... * (1 + pk + pk^2 + ... + pk^ak)。
// 3. 对每个质因子 p（次数 a），用循环求等比数列之和 sum = 1 + p + p^2 + ... + p^a，
//    注意用 long long 防止中间结果溢出。
// 4. 把所有部分积累乘即为答案。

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
            // 计算 1 + i + i^2 + ... + i^cnt
            long long sum = 1, pow = 1;
            for (int k = 1; k <= cnt; k++) {
                pow *= i;
                sum += pow;
            }
            ans *= sum;
        }
    }
    if (n > 1) {
        // 剩余质因子 p = n，次数 1，对应部分和为 1 + n
        ans *= (1 + n);
    }
    cout << ans << endl;
    return 0;
}
