#include <bits/stdc++.h>
using namespace std;

/*
思路：
1. 斐波那契数列：f1 = f2 = 1，fn = f(n-1) + f(n-2)。
2. 用两个逆序 int 数组 f1、f2 保存相邻两项，初始都为 1。
3. 从第 3 项递推到第 n 项：
   - 用高精度加法算出 f = f1 + f2；
   - 整体往前滚动：f1 变 f2，f2 变 f。
4. 最后反向输出 f2（即 fn），去掉前导零。
*/

int f1[505], f2[505], f[505];

int main() {
    int n;
    cin >> n;
    if (n == 1 || n == 2) { cout << 1 << endl; return 0; }

    // 初始化 f1=f2=1
    for (int i = 0; i < 505; i++) f1[i] = f2[i] = 0;
    f1[0] = 1; f2[0] = 1;

    for (int k = 3; k <= n; k++) {
        // f = f1 + f2
        int carry = 0;
        for (int i = 0; i < 505; i++) {
            f[i] = f1[i] + f2[i] + carry;
            carry = f[i] / 10;
            f[i] = f[i] % 10;
        }
        // 滚动：f1 <- f2, f2 <- f
        for (int i = 0; i < 505; i++) {
            f1[i] = f2[i];
            f2[i] = f[i];
        }
    }
    int pos = 505 - 1;
    while (pos > 0 && f2[pos] == 0) pos--;
    for (int i = pos; i >= 0; i--) cout << f2[i];
    cout << endl;
    return 0;
}
