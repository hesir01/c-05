// 思路：枚举内部元素，严格大于上下左右四邻即为靶心数
// 1. 靶心数不可能在边界上（要与上下左右比较），所以只需枚举 i = 2..n-1、j = 2..m-1。
// 2. 下标从 1 开始：a[1..n][1..m]，四个邻居分别是 a[i-1][j]、a[i+1][j]、a[i][j-1]、a[i][j+1]。
// 3. 若 a[i][j] 同时严格大于这四个数，就按输入顺序（逐行逐列）输出它，每行一个。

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
    for (int i = 2; i <= n - 1; ++i) {        // 边界不可能是靶心数
        for (int j = 2; j <= m - 1; ++j) {
            int x = a[i][j];
            if (x > a[i - 1][j] && x > a[i + 1][j] &&
                x > a[i][j - 1] && x > a[i][j + 1]) {
                cout << x << "\n";            // 严格大于上下左右四个邻居
            }
        }
    }
    return 0;
}
