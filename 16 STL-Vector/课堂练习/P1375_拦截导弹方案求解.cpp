// 思路：贪心 + lower_bound，求最少拦截系统数并输出每套系统拦截的高度
// 1. 一套系统只能拦截高度单调不升的导弹序列；把 n 发导弹按顺序分到若干套系统，
//    使每套系统内部高度不升，求最少套数并给出一种方案。
// 2. 贪心：对每发导弹高度 h，放进"当前末尾高度 >= h 且末尾最小"的那套系统
//    （保证末尾尽量小，给后续留余地）；若不存在这样的系统，就新建一套。
// 3. 用 vector tail 存各系统当前末尾高度，Lower_bound 找到第一个 >= h 的位置 k；
//    tail 始终保持递增，所以 lower_bound 适用；sys[k] 按拦截顺序记录高度。
// 4. 输出第一行为系统数 k，接下来 k 行格式为 "编号:高度1 高度2 ..."（样例格式）。
// 5. n <= 1000，导弹高度互不相等且 <= 30000。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<vector<int>> sys;      // sys[k] 为第 k+1 套系统拦截的高度序列
    vector<int> tail;             // tail[k] 为第 k+1 套系统当前末尾高度（递增）
    for (int i = 1; i <= n; ++i) {
        int h;
        cin >> h;
        auto it = lower_bound(tail.begin(), tail.end(), h);   // 找末尾 >= h 的最小系统
        int k = it - tail.begin();
        if (it == tail.end()) {
            tail.push_back(h);    // 没有能接住 h 的系统，新建一套
            sys.emplace_back();
        } else {
            *it = h;              // 更新该系统末尾高度
        }
        sys[k].push_back(h);      // 按拦截顺序记录
    }
    cout << sys.size() << "\n";
    for (size_t k = 0; k < sys.size(); ++k) {
        cout << k + 1 << ":";     // 输出系统编号
        for (size_t j = 0; j < sys[k].size(); ++j) {
            cout << sys[k][j] << (j + 1 < sys[k].size() ? " " : "");
        }
        cout << "\n";
    }
    return 0;
}
