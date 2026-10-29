#include <bits/stdc++.h>
using namespace std;

// 思路：
// 1. 对 k 个数求最大公因数，可用结合律：
//    gcd(a1, a2, ..., ak) = gcd(gcd(...), ak)。
// 2. 关键性质：gcd(a1+i, a2+i, ..., ak+i)
//    = gcd(a1+i, (a2+i)-(a1+i), (a3+i)-(a1+i), ...)
//    = gcd(a1+i, a2-a1, a3-a1, ..., ak-a1)。
//    也就是说，把后面所有数都减去第一个数，得到的一堆差值与 i 无关！
// 3. 预处理 D = gcd(a2-a1, a3-a1, ..., ak-a1)（k = 1 时 D = 0）。
// 4. 对每个询问 i，答案就是 gcd(a1 + i, D)。
//    （当 k = 1 时 D = 0，gcd(a1+i, 0) = a1+i，也正确。）

long long gcd(long long a, long long b) {
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    // 预计算所有差值的最大公约数 D
    long long D = 0; // 初始为 0（gcd(x, 0) = x）
    for (int i = 2; i <= n; i++) {
        long long diff = a[i] - a[1];
        if (diff < 0) diff = -diff; // 取绝对值
        D = gcd(D, diff);
    }

    while (q--) {
        long long i;
        cin >> i;
        cout << gcd(a[1] + i, D) << endl;
    }
    return 0;
}
