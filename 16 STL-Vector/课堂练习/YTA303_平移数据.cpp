// 思路：先输出 a[2..n]，最后输出 a[1]
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n; cin >> n;
    vector<int> a(n + 1);   // a[1..n]
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 2; i <= n; ++i) cout << a[i] << ' ';
    cout << a[1] << '\n';
    return 0;
}
