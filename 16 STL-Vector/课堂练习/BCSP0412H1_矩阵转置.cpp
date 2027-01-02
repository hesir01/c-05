// 思路：按下标映射 b[j][i] = a[i][j] 直接输出转置矩阵
// 1. 原矩阵 a 为 n 行 m 列，下标从 1 开始：a[1..n][1..m]。
// 2. 转置矩阵 b 为 m 行 n 列，满足 b[j][i] = a[i][j]。
// 3. 不需要额外开 b，外层枚举 j = 1..m（转置后的行），内层枚举 i = 1..n（转置后的列），
//    直接输出 a[i][j]，行末无多余空格。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> a(n + 1, vector<int>(m + 1));   // a[1..n][1..m]
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            cin >> a[i][j];
        }
    }
    for (int j = 1; j <= m; ++j) {        // 转置后的第 j 行
        for (int i = 1; i <= n; ++i) {    // 转置后的第 i 列
            cout << a[i][j] << (i < n ? " " : "\n");
        }
    }
    return 0;
}
