// 题目：计算2的N次方
// 思路：
// 1. 因为 N 最大为 100，2^100 约有 31 位，远超 long long，必须用高精度。
// 2. 用数组按"个位在前"逆序存储大整数：a[0] 是个位，a[1] 是十位……
// 3. 初始结果为 1（a[0]=1，长度为 1）。
// 4. 循环 N 次，每次把当前结果整体乘以 2：
//    - 对每一位，先用 t = a[i]*2 + 进位 计算，本位存 t%10，进位为 t/10。
//    - 末尾若还有进位，继续往后存。
// 5. 最后从高位到低位（数组末尾到开头）倒序输出即可得到 2^N。

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200;  // 2^100 约 31 位，开 200 足够
int a[MAXN];           // 逆序存储的大整数
int len;               // 当前位数

// 把当前大整数整体乘以 x（x 为小整数），并处理进位
void mul(int x) {
    int carry = 0;  // 进位
    for (int i = 0; i < len; i++) {
        int t = a[i] * x + carry;  // 当前位乘 2 再加上进位
        a[i] = t % 10;             // 本位结果
        carry = t / 10;            // 新的进位
    }
    while (carry > 0) {  // 最高位可能还有进位
        a[len++] = carry % 10;
        carry /= 10;
    }
}

int main() {
    int n;
    cin >> n;

    // 初始化结果为 1
    memset(a, 0, sizeof(a));
    a[0] = 1;
    len = 1;

    // 连续乘 n 次 2
    for (int i = 1; i <= n; i++) {
        mul(2);
    }

    // 倒序输出（高位在后）
    for (int i = len - 1; i >= 0; i--) {
        cout << a[i];
    }
    cout << endl;

    return 0;
}
