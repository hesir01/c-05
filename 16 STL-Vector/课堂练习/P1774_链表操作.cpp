// 思路：vector 模拟五种操作；区间 [X,Y] 为 [begin()+X-1, begin()+Y)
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
        else if (opt == 2) { int x; cin >> x; a.erase(a.begin() + x - 1); }
        else if (opt == 3) { int x, y; cin >> x >> y; sort(a.begin() + x - 1, a.begin() + y); }
        else if (opt == 4) { int x, y; cin >> x >> y; reverse(a.begin() + x - 1, a.begin() + y); }
        else {
            int x, y, z; cin >> x >> y >> z;
            auto l = a.begin() + x - 1, r = a.begin() + y;
            a.erase(remove_if(l, r, [z](int v) { return v == z; }), r);
        }
    }
    for (size_t i = 0; i < a.size(); ++i)
        cout << a[i] << (i + 1 < a.size() ? " " : "\n");
    if (a.empty()) cout << '\n';
    return 0;
}
