// 思路：vector 模拟四种指令，位置 k 按 1-based 转成迭代器 begin()+k-1
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n, m; cin >> n >> m;
    vector<long long> v;
    for (int i = 1; i <= n; ++i) { long long x; cin >> x; v.push_back(x); }
    while (m--) {
        int op; cin >> op;
        if (op == 1) { long long x; cin >> x; v.push_back(x); }
        else if (op == 2) v.pop_back();
        else if (op == 3) { int k; cin >> k; v.erase(v.begin() + k - 1); }
        else { int k; long long x; cin >> k >> x; v.insert(v.begin() + k - 1, x); }
    }
    for (size_t i = 0; i < v.size(); ++i)
        cout << v[i] << (i + 1 < v.size() ? " " : "");
    cout << '\n' << v.size() << '\n';
    return 0;
}
