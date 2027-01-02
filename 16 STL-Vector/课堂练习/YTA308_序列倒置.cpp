// 思路：用 vector 读入整个序列，倒序输出
// 1. 输入只有一行正整数序列，个数未给出，所以用 while (cin >> x) 一直读到 EOF。
// 2. 把读到的数依次 push_back 进 vector，元素个数就是 vector 的 size。
// 3. 从最后一个元素倒着遍历到第一个，依次输出，元素之间用一个空格隔开。
// 4. vector 本身按 0..size-1 存放；这里只做整体倒置，不涉及第 k 个位置的语义。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    vector<int> a;                 // 读入的整行序列
    int x;
    while (cin >> x) {
        a.push_back(x);
    }
    for (int i = (int)a.size() - 1; i >= 0; --i) {
        cout << a[i] << (i ? " " : "\n");   // 最后一个数后直接换行，行末无多余空格
    }
    return 0;
}
