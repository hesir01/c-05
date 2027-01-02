// 思路：读入 n 个数，跳过第 x 个后输出
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n; cin >> n;
    vector<int> a(n + 1);   // a[1..n]
    for (int i = 1; i <= n; ++i) cin >> a[i];
    int x; cin >> x;
    bool first = true;
    for (int i = 1; i <= n; ++i) {
        if (i == x) continue;
        if (!first) cout << ' ';
        cout << a[i]; first = false;
    }
    cout << '\n';
    return 0;
}
