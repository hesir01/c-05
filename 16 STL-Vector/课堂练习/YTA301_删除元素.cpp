// 思路：vector 存数组，跳过第 x 个位置后输出
// 1. 三行输入：n、n 个整数、要删除的位置 x；下标统一从 1 开始，a[1..n]。
// 2. 遍历 a[1..n]，跳过 i == x 的那个元素，其余按原顺序输出。
// 3. 用 first 标记是否为第一个输出的元素，保证元素间一个空格、行末无多余空格。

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
    bool first = true;
    for (int i = 1; i <= n; ++i) {
        if (i == x) {
            continue;              // 跳过被删元素
        }
        if (!first) {
            cout << " ";
        }
        cout << a[i];
        first = false;
    }
    cout << "\n";
    return 0;
}
