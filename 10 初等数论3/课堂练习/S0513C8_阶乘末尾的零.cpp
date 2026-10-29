#include <bits/stdc++.h>
using namespace std;

// 思路：
// 1. n! 末尾的 0 来自因子 10 = 2 * 5，而 2 的个数远多于 5，所以答案等于 n! 中质因子 5 的个数。
// 2. 根据勒让德定理，质因子 5 的个数
//    = floor(n/5) + floor(n/25) + floor(n/125) + ... 直到除数 > n。
// 3. 用循环不断令 p *= 5，累加 n / p，简单又不会真的去算巨大的 n!。
// 4. n <= 10^9，答案用 long long 存储。

int main() {
    long long n;
    cin >> n;
    long long ans = 0;
    for (long long p = 5; p <= n; p *= 5) {
        ans += n / p;
    }
    cout << ans << endl;
    return 0;
}
