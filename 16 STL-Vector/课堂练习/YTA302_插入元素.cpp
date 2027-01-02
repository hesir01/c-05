// 思路：用 vector 的 insert 在指定位置插入新元素
// 1. 四行输入：n、n 个整数、插入位置 x、待插入的数 y；下标从 1 开始，a[1..n]。
// 2. 因为 a[0] 占位，数组元素 a[x] 对应的迭代器是 a.begin() + x；
//    调用 insert(a.begin() + x, y) 会把 y 插到 a[x] 前面，原 a[x..n] 自动后移一格。
// 3. 插入后 vector 长度变为 n+2（含占位），输出 a[1..n+1]，元素间一个空格。
// 4. 用容器自带 insert，不必手动从后往前搬移元素。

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
    a.insert(a.begin() + x, y);    // 在 a[x] 前插入 y，原 a[x..n] 自动后移
    for (int i = 1; i <= n + 1; ++i) {
        cout << a[i] << (i <= n ? " " : "\n");
    }
    return 0;
}
