// 思路：
// 1. 读入两个正整数 a, b（均小于 1,000,000,000）。
// 2. 用欧几里得算法（辗转相除法）求它们的最大公约数。
// 3. 输出最大公约数。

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
    long long a, b;
    cin >> a >> b;

    cout << gcd(a, b) << endl;

    return 0;
}
