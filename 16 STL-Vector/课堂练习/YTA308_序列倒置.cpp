// 思路：读到 EOF 存入 vector，倒序输出
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    vector<int> a; int x;
    while (cin >> x) a.push_back(x);
    for (int i = (int)a.size() - 1; i >= 0; --i)
        cout << a[i] << (i ? " " : "\n");
    return 0;
}
