// 思路：
// 1. 读入数字个数 n，以及随后 n 个正整数。
// 2. 对每个数逐个判断是否为素数：1 不是素数，其余只需试除到 sqrt(x)，
//    若没有找到约数则是素数。
// 3. 素数输出 Yes，否则输出 No，用空格分隔。

#include <bits/stdc++.h>
using namespace std;

// 判断 x 是否为素数
bool isPrime(long long x) {
    if (x < 2)
        return false;
    for (long long i = 2; i * i <= x; i++)
        if (x % i == 0)
            return false;
    return true;
}

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        cout << (isPrime(x) ? "Yes" : "No") << " \n"[i == n - 1];
    }
    return 0;
}
