// 思路：按帖子编号开 vector 数组，逐条模拟 ADD / QUERY
// 1. 帖子编号与回复人 ID 都在 1..100000，开 vector<vector<int>> post(100001)，下标 1..100000，
//    post[0] 占位不用，与"编号从 1 开始"一致。
// 2. ADD x y：把回复人 ID y 追加到 post[x] 末尾（push_back）。
// 3. QUERY x y：查询 post[x] 的第 y 个回复，即 post[x][y-1]（位置 1-based，vector 下标 0-based）；
//    若 post[x].size() < y 则输出 -1。
// 4. N <= 100000，逐条处理即可。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    cin >> N;
    vector<vector<int>> post(100001);   // post[1..100000]，每个帖子存回复人 ID
    while (N--) {
        string op;
        int x, y;
        cin >> op >> x >> y;
        if (op == "ADD") {
            post[x].push_back(y);       // 追加一条回复
        } else {
            if (y <= (int)post[x].size()) {
                cout << post[x][y - 1] << "\n";   // 第 y 个回复
            } else {
                cout << -1 << "\n";     // 回复数不足 y
            }
        }
    }
    return 0;
}
