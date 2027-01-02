// 思路：N 个 vector 分别存数，输出前各自排序
// 1. 初始 N 个数组均为空，M 次操作每次把数 Y 加入第 X 个数组；下标从 1 开始，a[1..N]。
// 2. 用 vector<vector<int>> a(N + 1)，a[X].push_back(Y) 直接追加。
// 3. 最终输出 N 行：每行先输出该数组元素个数，再输出排序后的全部元素。
// 4. N <= 100000 但 M <= 3000，只有至多 3000 个数被存进去，空数组直接输出 0 即可。

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, M;
    cin >> N >> M;
    vector<vector<ll>> a(N + 1);        // a[1..N]，a[0] 占位
    while (M--) {
        int x;
        ll y;
        cin >> x >> y;
        a[x].push_back(y);              // 存入第 x 个数组
    }
    for (int i = 1; i <= N; ++i) {
        sort(a[i].begin(), a[i].end()); // 排序后再输出
        cout << a[i].size();            // 先输出个数
        for (ll v : a[i]) {
            cout << " " << v;
        }
        cout << "\n";
    }
    return 0;
}
