#include <bits/stdc++.h>
using namespace std;

// 思路：
// 1. 读入 n、上限 M 和序列。
// 2. 若某个元素本身 > M，则无论如何都超过上限，无解输出 -1。
// 3. 贪心按原顺序分段：维护当前段累加和 cur，
//    若加入 a 会超过 M，则另起一段（段数+1，cur 重置为 a）；否则 cur += a。
// 4. 输出最少段数。

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long M;
    cin >> n >> M;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) {
        if (a[i] > M) { cout << "-1\n"; return 0; }
    }
    int seg = 1;
    long long cur = 0;
    for (int i = 0; i < n; i++) {
        if (cur + a[i] > M) {
            seg++;
            cur = a[i];
        } else {
            cur += a[i];
        }
    }
    cout << seg << "\n";
    return 0;
}
