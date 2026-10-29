// 思路：
// 1. 读入数字个数 n，以及随后 n 个正整数。
// 2. 对每个数逐个判断是否为素数：
//    - 1 不是素数。
//    - 2 是素数（最小的偶素数）。
//    - 其他数 x 只需试除到 sqrt(x)，若没有约数则是素数。
// 3. 素数输出 Yes，否则输出 No，用空格分隔。

#include <bits/stdc++.h>
using namespace std;

// 判断 x 是否为素数
bool isPrime(long long x) {
    if (x < 2) return false;          // 1 和更小的数不是素数
    if (x == 2) return true;          // 2 是素数
    if (x % 2 == 0) return false;     // 偶数（除 2 外）都不是素数
    for (long long i = 3; i * i <= x; i += 2) {  // 只用奇数试除
        if (x % i == 0) return false;
    }
    return true;
}

int main() {
    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        if (isPrime(x)) cout << "Yes";
        else cout << "No";
        if (i != n - 1) cout << " ";  // 除最后一个数外用空格分隔
    }
    cout << endl;

    return 0;
}
