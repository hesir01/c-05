// 思路：用 vector 的 insert 在第 a 个位置后插入编号为 b 的人
// 1. 输入 n、原队列的 n 个编号、以及两个数 a、b；下标从 1 开始：p[1..n]，p[0] 占位。
// 2. 注意 a 是"第 a 个人"的位置，不是编号为 a 的人；b 是要插入的人的编号。
// 3. p[a] 对应 begin() + a，插到它后面即 insert(begin() + a + 1, b)，
//    原第 a+1..n 人自动后移，队列长度变为 n+1。
// 4. 输出 p[1..n+1]，编号间一个空格。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> p(n + 1);          // p[1..n]，p[0] 占位
    for (int i = 1; i <= n; ++i) {
        cin >> p[i];
    }
    int a, b;
    cin >> a >> b;                 // 插到第 a 个位置后面，新来的人编号为 b
    p.insert(p.begin() + a + 1, b); // 在 p[a+1] 前插入，即第 a 人之后
    for (int i = 1; i <= n + 1; ++i) {
        cout << p[i] << (i <= n ? " " : "\n");
    }
    return 0;
}
