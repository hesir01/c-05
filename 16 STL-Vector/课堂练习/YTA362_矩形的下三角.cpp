// 思路：第 i 行只输出矩阵的前 i 个数
// 1. 读入 n 和 n×n 矩阵，下标从 1 开始：a[1..n][1..n]。
// 2. 矩形的下三角：第 i 行输出前 i 个元素 a[i][1..i]，共输出 n 行。
// 3. 注意是"矩形"的下三角，每行长度随行号递增，不是对称交换，直接截短输出即可。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<vector<int>> a(n + 1, vector<int>(n + 1));   // a[1..n][1..n]
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            cin >> a[i][j];
        }
    }
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= i; ++j) {    // 第 i 行只输出前 i 个
            cout << a[i][j] << (j < i ? " " : "\n");
        }
    }
    return 0;
}
