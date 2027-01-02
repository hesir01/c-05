// 思路：把第 x 个及其后面的元素后移一格，再在 a[x] 放入 y
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n; cin >> n;
    vector<int> a(n + 2);   // a[1..n]，插入后 a[1..n+1]
    for (int i = 1; i <= n; ++i) cin >> a[i];
    int x, y; cin >> x >> y;
    for (int i = n; i >= x; --i) a[i + 1] = a[i];
    a[x] = y;
    for (int i = 1; i <= n + 1; ++i)
        cout << a[i] << (i <= n ? " " : "\n");
    return 0;
}
