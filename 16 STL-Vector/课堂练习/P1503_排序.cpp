// 思路：各数组先排序，再用 vector 自带字典序排序所有数组
// 1. 输入 N 个数组，每个数组先读 C 和 C 个整数；先对每个数组内部升序排序。
// 2. vector<int> 自带 operator< 就是字典序比较，直接 sort 整个 vector<vector<int>>，
//    即可按字典序把 N 个数组排好序（长度不同时按先出现的不同元素比较，前缀相同则短的在前）。
// 3. 按排好的顺序逐行输出各数组元素，元素间一个空格。
// 4. N、C <= 1000，直接排序即可。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    cin >> N;
    vector<vector<int>> a(N);
    for (int i = 0; i < N; ++i) {
        int C;
        cin >> C;
        a[i].resize(C);
        for (int j = 0; j < C; ++j) {
            cin >> a[i][j];
        }
        sort(a[i].begin(), a[i].end());   // 先排数组内部
    }
    sort(a.begin(), a.end());             // 再按字典序排 N 个数组
    for (const auto &v : a) {
        for (size_t j = 0; j < v.size(); ++j) {
            cout << v[j] << (j + 1 < v.size() ? " " : "");
        }
        cout << "\n";
    }
    return 0;
}
