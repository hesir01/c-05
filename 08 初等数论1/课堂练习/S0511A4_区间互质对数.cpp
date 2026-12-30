// 思路：
// 1. 读入区间左右端点 l, r。
// 2. 枚举区间内所有满足 i < j 的数对 (i, j)。
// 3. 若 gcd(i, j) == 1，说明 i 和 j 互质，计数加一。
// 4. 数据范围 r <= 1000，最多约 50 万对，直接双重循环即可。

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
    long long l, r;
    cin >> l >> r;

    long long cnt = 0; // 互质对的个数
    for (long long i = l; i <= r; i++) {
        for (long long j = i + 1; j <= r; j++) {
            if (gcd(i, j) == 1)
                cnt++;
        }
    }

    cout << cnt << endl;

    return 0;
}
