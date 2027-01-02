// 思路：先输出第 2..n 个元素，最后补上第 1 个元素
// 1. 输入 n 和 n 个正整数，下标从 1 开始：a[1..n]。
// 2. "第一个元素移到末尾，其余依次前移一格" 等价于输出序列 a[2], a[3], ..., a[n], a[1]。
// 3. 不需要真的搬动数据，直接按这个顺序输出即可。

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
    for (int i = 2; i <= n; ++i) {
        cout << a[i] << " ";       // 前面的元素依次前移
    }
    cout << a[1] << "\n";          // 原第一个元素放到最后
    return 0;
}
