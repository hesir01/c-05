// 思路：第 i 行只输出前 i 个数
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n; cin >> n;
    vector<vector<int>> a(n + 1, vector<int>(n + 1));   // a[1..n][1..n]
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) cin >> a[i][j];
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= i; ++j)
            cout << a[i][j] << (j < i ? " " : "\n");
    }
    return 0;
}
