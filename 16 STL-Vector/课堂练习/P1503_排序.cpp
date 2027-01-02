// 思路：各数组先排序，再用 vector 自带字典序 operator< 对 N 个数组排序
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int N; cin >> N;
    vector<vector<int>> a(N);
    for (int i = 0; i < N; ++i) {
        int C; cin >> C;
        a[i].resize(C);
        for (int j = 0; j < C; ++j) cin >> a[i][j];
        sort(a[i].begin(), a[i].end());
    }
    sort(a.begin(), a.end());
    for (const auto &v : a) {
        for (size_t j = 0; j < v.size(); ++j)
            cout << v[j] << (j + 1 < v.size() ? " " : "");
        cout << '\n';
    }
    return 0;
}
