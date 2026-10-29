// 思路：
// 1. 读入分子 p 和分母 q。
// 2. 求 p 和 q 的最大公约数 g。
// 3. 分子分母同时除以 g，得到最简分数。
// 4. 按 "分子/分母" 的格式输出。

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
    long long p, q;
    cin >> p >> q;

    long long g = gcd(p, q);
    cout << p / g << "/" << q / g << endl;

    return 0;
}
