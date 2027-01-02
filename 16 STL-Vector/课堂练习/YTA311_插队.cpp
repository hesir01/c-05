// 思路：在第 a 个位置的人后面插入编号为 b 的人
// 1. 输入 n、原队列的 n 个编号、以及两个数 a、b；下标从 1 开始：p[1..n]。
// 2. 注意 a 是"第 a 个人"的位置，不是编号为 a 的人；b 是要插入的人的编号。
// 3. 按原顺序输出 p[1..n]，输出完 p[a] 后紧接着输出 b，即为插入后的队列。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> p(n + 1);          // p[1..n]，a[0] 占位
    for (int i = 1; i <= n; ++i) {
        cin >> p[i];
    }
    int a, b;
    cin >> a >> b;                 // 插到第 a 个位置后面，新来的人编号为 b
    bool first = true;
    for (int i = 1; i <= n; ++i) {
        if (!first) {
            cout << " ";
        }
        cout << p[i];
        first = false;
        if (i == a) {
            cout << " " << b;      // 第 a 人之后插入编号 b
            first = false;
        }
    }
    cout << "\n";
    return 0;
}
