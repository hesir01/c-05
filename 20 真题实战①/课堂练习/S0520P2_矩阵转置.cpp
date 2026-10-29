/* 题目：矩阵转置（S0520P2）
 * 思路：
 * 1. 读入 n 行 m 列的矩阵存入二维数组；
 * 2. 转置后第 i 行第 j 列变为第 j 行第 i 列，即按列优先顺序输出：
 *    先输出第 1 列的所有元素（作为新矩阵第 1 行），再输出第 2 列……
 * 3. 每行元素之间用空格隔开，行末不输出多余空格。
 */
#include <bits/stdc++.h>
using namespace std;

int n, m;                  // 原矩阵为 n 行 m 列
int a[1005][1005];         // 存放原矩阵，下标从 1 开始

int main() {
    ios::sync_with_stdio(false);  // 数据量最大 10^6，加快读入
    cin.tie(0);
    cin >> n >> m;
    for (int i = 1; i <= n; i++)      // 读入原矩阵
        for (int j = 1; j <= m; j++)
            cin >> a[i][j];
    for (int j = 1; j <= m; j++) {    // 转置后共 m 行：依次输出原矩阵的每一列
        for (int i = 1; i <= n; i++) {
            cout << a[i][j];
            if (i < n) cout << ' ';   // 行内空格分隔，行末不加
        }
        cout << '\n';
    }
    return 0;
}
