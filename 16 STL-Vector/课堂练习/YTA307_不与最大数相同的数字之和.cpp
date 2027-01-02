// 思路：先求最大数与总和，再减去所有等于最大数的元素
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n; cin >> n;
    vector<long long> a(n + 1);   // a[1..n]
    long long sum = 0, mx = LLONG_MIN;
    for (int i = 1; i <= n; ++i) { cin >> a[i]; sum += a[i]; mx = max(mx, a[i]); }
    for (int i = 1; i <= n; ++i)
        if (a[i] == mx) sum -= mx;
    cout << sum << '\n';
    return 0;
}
