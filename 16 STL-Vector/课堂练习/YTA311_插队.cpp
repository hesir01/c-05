// 思路：在第 a 个位置的人后面插入编号 b（a 是位置，不是编号）
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n; cin >> n;
    vector<int> p(n + 1);   // p[1..n]
    for (int i = 1; i <= n; ++i) cin >> p[i];
    int a, b; cin >> a >> b;
    bool first = true;
    for (int i = 1; i <= n; ++i) {
        if (!first) cout << ' ';
        cout << p[i]; first = false;
        if (i == a) { cout << ' ' << b; first = false; }
    }
    cout << '\n';
    return 0;
}
