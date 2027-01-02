// 思路：vector 模拟五种区间/单点操作
// 1. 数组下标按题目从 1 开始，STL 迭代器从 0 开始，区间 [X, Y] 对应
//    [begin() + X - 1, begin() + Y)，注意插入时 X=0 表示开头插入。
// 2. 操作 1：在第 X 个数后插入 Y，即 insert(begin() + X, Y)；
//    操作 2：删除第 X 个数，即 erase(begin() + X - 1)。
// 3. 操作 3：sort 排序 [X, Y]；操作 4：reverse 翻转 [X, Y]；
//    操作 5：在 [X, Y] 内用 remove_if 删掉所有值为 Z 的元素，再 erase 尾部多余空间。
// 4. 操作 3/4/5 各不超过 10 次，N、M <= 100000，vector 直接模拟可以通过。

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
            a.insert(a.begin() + x, y);          // 第 x 个数之后插入 y
        } else if (opt == 2) {
            int x;
            cin >> x;
            a.erase(a.begin() + x - 1);          // 删除第 x 个数
        } else if (opt == 3) {
            int x, y;
            cin >> x >> y;
            sort(a.begin() + x - 1, a.begin() + y);   // 排序 a[x..y]
        } else if (opt == 4) {
            int x, y;
            cin >> x >> y;
            reverse(a.begin() + x - 1, a.begin() + y); // 翻转 a[x..y]
        } else {
            int x, y, z;
            cin >> x >> y >> z;
            auto l = a.begin() + x - 1;
            auto r = a.begin() + y;
            a.erase(remove_if(l, r, [z](int v) { return v == z; }), r);
        }
    }
    for (size_t i = 0; i < a.size(); ++i) {
        cout << a[i] << (i + 1 < a.size() ? " " : "\n");
    }
    return 0;
}
