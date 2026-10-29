/*
 * 题目：杨辉三角（S0522P2）
 * 思路：
 * 1. 读入行数 n（n <= 34，第 34 行最大值约 1e9 以内，long long 绝对安全）。
 * 2. 用二维数组 c 递推：第 i 行第 1 个和第 i 个都是 1，
 *    中间每个数 c[i][j] = c[i-1][j-1] + c[i-1][j]（上一行左右两数之和）。
 * 3. 逐行输出：每行内元素用空格分隔，行与行之间换行。
 */
#include <bits/stdc++.h>
using namespace std;

long long c[40][40];  // c[i][j]：杨辉三角第 i 行第 j 个数（1 基）

int main() {
    int n;
    cin >> n;

    // 1. 递推生成杨辉三角的前 n 行
    for (int i = 1; i <= n; i++) {
        c[i][1] = 1;             // 每行第一个数是 1
        c[i][i] = 1;             // 每行最后一个数是 1
        for (int j = 2; j < i; j++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];  // 上一行左右两数之和
        }
    }

    // 2. 逐行输出，行内用空格分隔
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            cout << c[i][j];
            if (j < i) cout << ' ';
        }
        cout << endl;
    }

    return 0;
}
