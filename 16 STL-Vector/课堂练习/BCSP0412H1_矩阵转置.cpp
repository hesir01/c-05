// 思路：b[j][i] = a[i][j]，按转置后的行列顺序输出
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n, m; cin >> n >> m;
    vector<vector<int>> a(n + 1, vector<int>(m + 1));   // a[1..n][1..m]
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) cin >> a[i][j];
    for (int j = 1; j <= m; ++j) {
        for (int i = 1; i <= n; ++i)
            cout << a[i][j] << (i < n ? " " : "\n");
    }
    return 0;
}
