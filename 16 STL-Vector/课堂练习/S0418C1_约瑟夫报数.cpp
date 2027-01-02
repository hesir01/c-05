// 思路：布尔数组标记出圈，从 1 号开始绕圈报数，数到 m 输出并标记
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n, m; cin >> n >> m;
    vector<bool> out(n + 1, false);   // out[1..n]
    int pos = 1, left = n;
    bool first = true;
    while (left > 0) {
        int cnt = 0;
        while (true) {
            if (!out[pos]) ++cnt;
            if (cnt == m) break;
            pos = pos % n + 1;
        }
        out[pos] = true; --left;
        if (!first) cout << ' ';
        cout << pos; first = false;
        pos = pos % n + 1;
    }
    cout << '\n';
    return 0;
}
