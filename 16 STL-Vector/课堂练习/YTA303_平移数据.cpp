// 思路：用 vector 的 push_back 和 erase 把第一个元素移到末尾
// 1. 输入 n 和 n 个正整数，下标从 1 开始：a[1..n]，a[0] 占位。
// 2. 先把 a[1] 追加到末尾 push_back(a[1])，再 erase(a.begin() + 1) 删掉原来的第一个元素，
//    其余元素自然前移一格，等价于"第一个元素移到末尾，后面依次前移"。
// 3. 注意必须先追加再删除，避免删除后 a[1] 已变成原第二个元素。
// 4. 输出 a[1..n]，元素间一个空格。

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
    a.push_back(a[1]);             // 原第一个元素追加到末尾
    a.erase(a.begin() + 1);        // 删掉原 a[1]，其余元素自然前移
    for (int i = 1; i <= n; ++i) {
        cout << a[i] << (i < n ? " " : "\n");
    }
    return 0;
}
