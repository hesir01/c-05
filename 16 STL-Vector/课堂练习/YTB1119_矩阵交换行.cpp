// 思路：vector 存 5x5 矩阵，swap 直接交换两行
// 1. 前 5 行读入 5x5 矩阵，第 6 行给出两个整数 m、n；下标从 1 开始：a[1..5][1..5]。
// 2. vector<vector<int>> 的每一行本身是一个 vector，swap(a[m], a[n]) 即可整行交换。
// 3. 按行输出交换后的矩阵，元素间一个空格。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    vector<vector<int>> a(6, vector<int>(6));   // a[1..5][1..5]，下标 0 占位
    for (int i = 1; i <= 5; ++i) {
        for (int j = 1; j <= 5; ++j) {
            cin >> a[i][j];
        }
    }
    int m, n;
    cin >> m >> n;
    swap(a[m], a[n]);                           // 整行交换
    for (int i = 1; i <= 5; ++i) {
        for (int j = 1; j <= 5; ++j) {
            cout << a[i][j] << (j < 5 ? " " : "\n");
        }
    }
    return 0;
}
