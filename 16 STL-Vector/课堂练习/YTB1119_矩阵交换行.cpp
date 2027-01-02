// 思路：读入 5x5 矩阵，交换第 m 行和第 n 行后输出
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    vector<vector<int>> a(6, vector<int>(6));   // a[1..5][1..5]
    for (int i = 1; i <= 5; ++i)
        for (int j = 1; j <= 5; ++j) cin >> a[i][j];
    int m, n; cin >> m >> n;
    swap(a[m], a[n]);
    for (int i = 1; i <= 5; ++i) {
        for (int j = 1; j <= 5; ++j)
            cout << a[i][j] << (j < 5 ? " " : "\n");
    }
    return 0;
}
