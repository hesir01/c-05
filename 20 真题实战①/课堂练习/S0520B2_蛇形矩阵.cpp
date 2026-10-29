/* 题目：蛇形矩阵（S0520B2）
 * 思路：
 * 1. 观察规律：矩阵按反对角线（i+j 为定值）依次填数；
 * 2. 第 1、3、5……条对角线（i+j = 2, 4, 6……）从最上方往左下方向填；
 *    第 2、4、6……条对角线（i+j = 3, 5, 7……）从最下方往右上方向填；
 * 3. 用变量 num 从 1 开始，按上述顺序依次给每条对角线上的格子赋值，最后输出整个矩阵。
 */
#include <bits/stdc++.h>
using namespace std;

int n;
int a[105][105];  // 结果矩阵，下标从 1 开始

int main() {
    cin >> n;
    int num = 1;  // 当前要填的数字
    // s 是反对角线上 i+j 的值，范围 2 ~ 2n
    for (int s = 2; s <= 2 * n; s++) {
        // 对角线上 i 的范围：max(1, s-n) ~ min(n, s-1)
        int lo = max(1, s - n), hi = min(n, s - 1);
        if (s % 2 == 0) {
            // 偶数对角线（第 1、3、5……条）：从上往下（往左下方向）填
            for (int i = lo; i <= hi; i++) a[i][s - i] = num++;
        } else {
            // 奇数对角线（第 2、4、6……条）：从下往上（往右上方向）填
            for (int i = hi; i >= lo; i--) a[i][s - i] = num++;
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cout << a[i][j];
            if (j < n) cout << ' ';  // 行内空格分隔，行末不加
        }
        cout << '\n';
    }
    return 0;
}
