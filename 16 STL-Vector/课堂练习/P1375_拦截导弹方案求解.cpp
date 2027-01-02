// 思路：贪心，每发导弹放进末尾高度 >= 它且末尾最小的系统（lower_bound），否则新建一套
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n; cin >> n;
    vector<vector<int>> sys;   // sys[i] 为第 i+1 套系统按拦截顺序记录的高度
    vector<int> tail;          // tail[i] 为第 i+1 套系统当前末尾高度（递增）
    for (int i = 1; i <= n; ++i) {
        int h; cin >> h;
        auto it = lower_bound(tail.begin(), tail.end(), h);
        int k = it - tail.begin();
        if (it == tail.end()) { tail.push_back(h); sys.emplace_back(); }
        else *it = h;
        sys[k].push_back(h);
    }
    cout << sys.size() << '\n';
    for (size_t k = 0; k < sys.size(); ++k) {
        cout << k + 1 << ':';
        for (size_t j = 0; j < sys[k].size(); ++j) cout << sys[k][j] << (j + 1 < sys[k].size() ? " " : "");
        cout << '\n';
    }
    return 0;
}
