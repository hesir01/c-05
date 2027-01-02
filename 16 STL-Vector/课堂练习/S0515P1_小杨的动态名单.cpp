// 思路：用 vector 模拟名单的四种调整指令
// 1. 名单初始有 n 个编号，m 条指令，编号可达 10^9，用 long long 存。
// 2. 四种操作：1 x 末尾追加(push_back)；2 删除末尾(pop_back)；
//    3 k 删除第 k 个(erase)；4 k x 在第 k 个位置前插入(insert)，k 可等于当前人数+1。
// 3. STL 迭代器用 0 起始：第 k 个位置对应 begin() + k - 1（位置仍按 1-based 理解）。
// 4. 最后输出完整名单（空名单时第一行为空行）和最终人数。

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    vector<ll> v;
    for (int i = 1; i <= n; ++i) {
        ll x;
        cin >> x;
        v.push_back(x);            // 读入初始名单
    }
    while (m--) {
        int op;
        cin >> op;
        if (op == 1) {
            ll x;
            cin >> x;
            v.push_back(x);        // 末尾追加
        } else if (op == 2) {
            v.pop_back();          // 删除末尾
        } else if (op == 3) {
            int k;
            cin >> k;
            v.erase(v.begin() + k - 1);   // 删除第 k 个
        } else {
            int k;
            ll x;
            cin >> k >> x;
            v.insert(v.begin() + k - 1, x); // 在第 k 个位置前插入
        }
    }
    for (size_t i = 0; i < v.size(); ++i) {
        cout << v[i] << (i + 1 < v.size() ? " " : "");
    }
    cout << "\n" << v.size() << "\n";      // 空名单时第一行即为换行
    return 0;
}
