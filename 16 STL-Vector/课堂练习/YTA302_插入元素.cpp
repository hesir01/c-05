// 思路：数组后移一格，再在指定位置放入新数
// 1. 四行输入：n、n 个整数、插入位置 x、待插入的数 y；下标从 1 开始，a[1..n]。
// 2. 插入后数组长度变为 n+1，先把 a[x..n] 从后往前整体后移一格：a[i+1] = a(i)。
//    必须从后往前移，否则会覆盖还没搬走的元素。
// 3. 空出 a[x] 后令 a[x] = y，再输出 a[1..n+1]。
// 4. vector 开 n+2 个空间，保证 a[n+1] 可写。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> a(n + 2);          // a[1..n]，插入后为 a[1..n+1]
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }
    int x, y;
    cin >> x >> y;
    for (int i = n; i >= x; --i) {
        a[i + 1] = a[i];           // 从后往前后移一格
    }
    a[x] = y;                      // 腾出的位置放入 y
    for (int i = 1; i <= n + 1; ++i) {
        cout << a[i] << (i <= n ? " " : "\n");
    }
    return 0;
}
