// 思路：vector 数组按帖子编号存回复人 ID，QUERY x y 取第 y 个（1-based）
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int N; cin >> N;
    vector<vector<int>> post(100001);   // post[1..100000]
    while (N--) {
        string op; int x, y; cin >> op >> x >> y;
        if (op == "ADD") post[x].push_back(y);
        else cout << (y <= (int)post[x].size() ? post[x][y - 1] : -1) << '\n';
    }
    return 0;
}
