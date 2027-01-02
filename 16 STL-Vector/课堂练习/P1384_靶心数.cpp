// 思路：枚举内部位置 (2..n-1, 2..m-1)，严格大于上下左右四个邻居即输出
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n, m; cin >> n >> m;
    vector<vector<int>> a(n + 1, vector<int>(m + 1));   // a[1..n][1..m]
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) cin >> a[i][j];
    for (int i = 2; i <= n - 1; ++i) {
        for (int j = 2; j <= m - 1; ++j) {
            int x = a[i][j];
            if (x > a[i-1][j] && x > a[i+1][j] && x > a[i][j-1] && x > a[i][j+1])
                cout << x << '\n';
        }
    }
    return 0;
}
