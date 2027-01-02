// 思路：二维数组递推生成杨辉三角
// 1. 杨辉三角第 i 行有 i 个数，首尾均为 1，中间满足 tri[i][j] = tri[i-1][j-1] + tri[i-1][j]。
// 2. 下标从 1 开始：tri[1..n][1..i]，边读边算边输出，不浪费空间。
// 3. n <= 15，第 15 行最大值为 C(14,7) = 3432，int 足够，这里用 long long 更稳妥。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<vector<long long>> tri(n + 1, vector<long long>(n + 1));   // tri[1..n][1..i]
    for (int i = 1; i <= n; ++i) {
        tri[i][1] = tri[i][i] = 1;        // 每行首尾为 1
        for (int j = 2; j < i; ++j) {
            tri[i][j] = tri[i - 1][j - 1] + tri[i - 1][j];   // 递推中间元素
        }
        for (int j = 1; j <= i; ++j) {
            cout << tri[i][j] << (j < i ? " " : "\n");
        }
    }
    return 0;
}
