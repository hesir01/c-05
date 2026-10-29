#include <bits/stdc++.h>
using namespace std;

// 思路：
// 1. 读入 n（2 <= n <= 1e9）。
// 2. 从 p=2 试除到 sqrt(n)：统计 n 能被 p 整除的次数 e，
//    若 e>0 则记录因子 p（指数为 1 时省略 ^1）。
// 3. 若最后 n>1，说明剩下一个质因数（大于 sqrt 的素数）。
// 4. 按从小到大顺序用 '*' 连接输出。

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;
    cin >> n;
    vector<string> parts;
    for (long long p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            int e = 0;
            while (n % p == 0) { n /= p; e++; }
            if (e == 1) parts.push_back(to_string(p));
            else parts.push_back(to_string(p) + "^" + to_string(e));
        }
    }
    if (n > 1) parts.push_back(to_string(n));
    for (int i = 0; i < (int)parts.size(); i++) {
        cout << parts[i] << (i + 1 == (int)parts.size() ? "" : "*");
    }
    cout << "\n";
    return 0;
}
