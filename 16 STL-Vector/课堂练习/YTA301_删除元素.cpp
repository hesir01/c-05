// 思路：用 vector 的 erase 删除指定位置的元素
// 1. 三行输入：n、n 个整数、要删除的位置 x；下标从 1 开始，a[1..n]，a[0] 占位。
// 2. 因为 a[0] 占位，数组元素 a[x] 对应的迭代器是 a.begin() + x，
//    调用 erase(a.begin() + x) 即可把第 x 个位置的元素删掉，后面的元素自动前移。
// 3. 删除后 vector 长度变为 n，直接输出 a[1..n-1]，元素间一个空格。
// 4. 用容器自带 erase，不必手动搬移数组元素。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> a(n + 1);          // a[1..n]，a[0] 占位
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }
    int x;
    cin >> x;                      // 要删除的第 x 个位置
    a.erase(a.begin() + x);        // 删除 a[x]，对应 begin() + x（下标 0 占位）
    for (int i = 1; i < (int)a.size(); ++i) {
        cout << a[i] << (i + 1 < (int)a.size() ? " " : "\n");
    }
    return 0;
}
