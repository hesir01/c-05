// 思路：N 个 vector 分别存数，输出前各自排序
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int N, M; cin >> N >> M;
    vector<vector<int>> a(N + 1);   // a[1..N]
    while (M--) {
        int x; long long y; cin >> x >> y;
        a[x].push_back(y);
    }
    for (int i = 1; i <= N; ++i) {
        sort(a[i].begin(), a[i].end());
        cout << a[i].size();
        for (int v : a[i]) cout << ' ' << v;
        cout << '\n';
    }
    return 0;
}
