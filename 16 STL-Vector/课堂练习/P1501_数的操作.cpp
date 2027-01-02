// 思路：vector 模拟插入/删除，第 X 个数之后即 begin()+X（X=0 为开头）
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int N, M; cin >> N >> M;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) cin >> a[i];
    while (M--) {
        int opt; cin >> opt;
        if (opt == 1) { int x, y; cin >> x >> y; a.insert(a.begin() + x, y); }
        else { int x; cin >> x; a.erase(a.begin() + x - 1); }
    }
    for (size_t i = 0; i < a.size(); ++i)
        cout << a[i] << (i + 1 < a.size() ? " " : "\n");
    if (a.empty()) cout << '\n';
    return 0;
}
