// 题目：细胞分裂（求 2^n 的精确值）
// 思路：
// 1. n 最大为 1000，2^1000 约有 302 位，必须用高精度。
// 2. 用数组逆序存储大整数（个位 a[0]，十位 a[1]……）。
// 3. 初始为 1，然后反复"高精度乘小整数 2"共 n 次：
//    - 每位 t = a[i]*2 + 进位，本位 t%10，进位 t/10；
//    - 末尾进位用 while 吐完。
// 4. 倒序输出即为 2^n。注意 n=0 时结果为 1。

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 400;  // 2^1000 约 302 位，开 400 足够
int a[MAXN];
int len;

// 当前大整数整体乘以 x（x 为小整数）
void mul(int x) {
    int carry = 0;
    for (int i = 0; i < len; i++) {
        int t = a[i] * x + carry;
        a[i] = t % 10;
        carry = t / 10;
    }
    while (carry > 0) {
        a[len++] = carry % 10;
        carry /= 10;
    }
}

int main() {
    int n;
    cin >> n;

    memset(a, 0, sizeof(a));
    a[0] = 1;  // 初始为 1
    len = 1;

    for (int i = 1; i <= n; i++) {
        mul(2);
    }

    for (int i = len - 1; i >= 0; i--) {
        cout << a[i];
    }
    cout << endl;

    return 0;
}
