// 思路：递推 tri[i][j] = tri[i-1][j-1] + tri[i-1][j]，边界为 1
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n; cin >> n;
    vector<vector<long long>> tri(n + 1, vector<long long>(n + 1));   // tri[1..n][1..i]
    for (int i = 1; i <= n; ++i) {
        tri[i][1] = tri[i][i] = 1;
        for (int j = 2; j < i; ++j) tri[i][j] = tri[i-1][j-1] + tri[i-1][j];
        for (int j = 1; j <= i; ++j)
            cout << tri[i][j] << (j < i ? " " : "\n");
    }
    return 0;
}
