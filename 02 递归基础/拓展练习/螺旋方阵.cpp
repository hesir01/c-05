#include <bits/stdc++.h>
using namespace std;
// 函数的功能：给方阵的一周赋值
int a[15][15];
int n;
void fun(int x, int y, int len, int k) {

    if (len == 0)
        return;
    if (len == 1) {
        a[x][y] = k;
        return;
    }

    // 上
    for (int i = 0; i < len; i++)
        a[x][y + i] = k++;

    // 右
    for (int i = 1; i < len; i++)
        a[x + i][y + len - 1] = k++;

    // 下
    for (int i = len - 2; i >= 0; i--)
        a[x + len - 1][y + i] = k++;

    // 左
    for (int i = len - 2; i > 0; i--)
        a[x + i][y] = k++;

    fun(x + 1, y + 1, len - 2, k);
}
int main() {

    cin >> n;

    fun(1, 1, n, 1);

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++)
            cout << setw(3) << a[i][j];
        cout << endl;
    }

    return 0;
}
