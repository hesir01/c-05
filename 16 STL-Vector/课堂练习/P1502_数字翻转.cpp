// 思路：reverse 翻转指定区间
// 1. 数组下标从 1 开始：a[1..N]，每次操作给出区间 [X, Y]。
// 2. STL 迭代器区间为左闭右开 [begin()+k-1, begin()+k)，所以 [X, Y] 对应
//    [a.begin() + X, a.begin() + Y + 1)，直接调用 reverse 即可。
// 3. N、M <= 1000，逐次翻转完全来得及。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, M;
    cin >> N >> M;
    vector<int> a(N + 1);          // a[1..N]，a[0] 占位
    for (int i = 1; i <= N; ++i) {
        cin >> a[i];
    }
    while (M--) {
        int x, y;
        cin >> x >> y;
        reverse(a.begin() + x, a.begin() + y + 1);   // 翻转 a[x..y]
    }
    for (int i = 1; i <= N; ++i) {
        cout << a[i] << (i < N ? " " : "\n");
    }
    return 0;
}
