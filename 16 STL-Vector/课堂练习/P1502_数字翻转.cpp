// 思路：reverse 翻转 [X, Y]，1-based 下标转迭代器 [begin()+X-1, begin()+Y)
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int N, M; cin >> N >> M;
    vector<int> a(N + 1);   // a[1..N]
    for (int i = 1; i <= N; ++i) cin >> a[i];
    while (M--) {
        int x, y; cin >> x >> y;
        reverse(a.begin() + x, a.begin() + y + 1);
    }
    for (int i = 1; i <= N; ++i)
        cout << a[i] << (i < N ? " " : "\n");
    return 0;
}
