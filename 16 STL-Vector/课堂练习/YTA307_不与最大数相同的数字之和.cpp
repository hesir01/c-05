// 思路：先求总和与最大值，再扣掉所有等于最大数的元素
// 1. 用 vector 存 N 个数，下标从 1 开始：a[1..N]，a[0] 占位。
// 2. 读入时同时累加总和 sum，并用 max 维护最大值 mx。
// 3. 再遍历一遍，凡是 a[i] == mx 就从 sum 中减去它（最大值可能出现多次，都要排除）。
// 4. 每个整数范围可达 ±10^6，N <= 100，总和可能到 10^8，用 long long 防溢出。

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<ll> a(n + 1);           // a[1..n]，a[0] 占位
    ll sum = 0;
    ll mx = LLONG_MIN;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        sum += a[i];
        mx = max(mx, a[i]);        // 维护当前最大值
    }
    for (int i = 1; i <= n; ++i) {
        if (a[i] == mx) {
            sum -= mx;             // 去掉所有与最大数相同的数
        }
    }
    cout << sum << "\n";
    return 0;
}
