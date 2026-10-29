// 思路：
// 1. 用欧几里得算法（辗转相除法）求两个数的最大公约数 gcd(a, b)。
// 2. 两个数的最小公倍数 lcm(a, b) = a / gcd(a, b) * b，
//    先除后乘可以避免 a*b 溢出 long long。
// 3. 第一行输出最大公约数，第二行输出最小公倍数。
// 4. 数据范围 a, b <= 10^9，用 long long 存储结果防止溢出。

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

    long long g = gcd(a, b);          // 最大公约数
    long long l = a / g * b;          // 最小公倍数：先除后乘

    cout << g << endl;
    cout << l << endl;

    return 0;
}
