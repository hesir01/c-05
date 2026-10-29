#include <bits/stdc++.h>
using namespace std;

/*
思路：
1. 读入起点 x、步长 y（超大数，字符串）、步数 k（long long 即可）。
2. 把 x 逆序存入数组 cur，y 逆序存入数组 add（低位在下标 0）。
3. 重复 k 次：cur = cur + add（高精度加法，逐位相加并进位）。
4. k 为 0 时直接输出 x 本身；否则输出加完 k 次后的 cur，去掉前导零。
*/

int cur[505], add[505];
const int MAXD = 505;

int main() {
    string xs, ys;
    long long k;
    cin >> xs >> ys >> k;
    int lx = xs.length(), ly = ys.length();
    for (int i = 0; i < lx; i++) cur[i] = xs[lx - 1 - i] - '0';
    for (int i = 0; i < ly; i++) add[i] = ys[ly - 1 - i] - '0';

    while (k--) {
        int carry = 0;
        for (int i = 0; i < MAXD; i++) {
            cur[i] = cur[i] + add[i] + carry;
            carry = cur[i] / 10;
            cur[i] = cur[i] % 10;
        }
    }
    int pos = MAXD - 1;
    while (pos > 0 && cur[pos] == 0) pos--;
    for (int i = pos; i >= 0; i--) cout << cur[i];
    cout << endl;
    return 0;
}
