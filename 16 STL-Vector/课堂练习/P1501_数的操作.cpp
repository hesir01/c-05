// 思路：vector 模拟插入与删除
// 1. 数组初始 N 个数，M 次操作；操作 1 为在第 X 个数之后插入 Y，操作 2 为删除第 X 个数。
// 2. STL 迭代器从 0 开始，但题目位置从 1 开始：
//    "第 X 个数之后" = begin() + X（X=0 即开头，正好是 begin()）；
//    "删除第 X 个数" = erase(begin() + X - 1)。
// 3. 最后按当前顺序输出数组元素，空格隔开。
// 4. N、M <= 100000，vector 的插入/删除会搬移元素，本题按容器 vector 练习直接模拟。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, M;
    cin >> N >> M;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    while (M--) {
        int opt;
        cin >> opt;
        if (opt == 1) {
            int x, y;
            cin >> x >> y;
            a.insert(a.begin() + x, y);       // 第 x 个数之后插入 y（x=0 为开头）
        } else {
            int x;
            cin >> x;
            a.erase(a.begin() + x - 1);       // 删除第 x 个数
        }
    }
    for (size_t i = 0; i < a.size(); ++i) {
        cout << a[i] << (i + 1 < a.size() ? " " : "\n");
    }
    return 0;
}
