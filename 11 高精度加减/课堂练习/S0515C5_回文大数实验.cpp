#include <bits/stdc++.h>
using namespace std;

/*
思路：
1. 读入大数 n（字符串）。
2. 把 n 反转得到 m：把 n 的字符从后往前拼接成字符串，再去掉前面的前导零
   （这些前导零对应 n 末尾的零），得到真正的“反转数”。
3. 高精度加法计算 n + m：
   - n 逆序存入数组 a，m 逆序存入数组 b；
   - 逐位相加并进位，结果存入 c。
4. 第一行输出 n + m。
5. 第二行判断 n + m 是否为回文数：回文即正读反读相同，
   对结果 c（低位在前）而言，等价于满足 c[i] == c[L-1-i]（L 为长度）。
*/

int a[2005], b[2005], c[2005];

int main() {
    string n;
    cin >> n;
    int len = n.length();
    // n 逆序存入 a（低位在下标 0）
    for (int i = 0; i < len; i++) a[i] = n[len - 1 - i] - '0';

    // 构造反转数 m：把 n 倒过来，再去掉前面（高位）的前导零
    string rev = "";
    for (int i = len - 1; i >= 0; i--) rev += n[i]; // 反转
    int st = 0;
    while (st < rev.length() - 1 && rev[st] == '0') st++; // 去前导零
    // m 逆序存入 b（低位在下标 0）
    int blen = 0;
    for (int i = rev.length() - 1; i >= st; i--) b[blen++] = rev[i] - '0';

    // 高精度加法 n + m
    int carry = 0;
    int maxlen = max(len, blen);
    for (int i = 0; i < maxlen; i++) {
        int x = a[i] + b[i] + carry;
        c[i] = x % 10;
        carry = x / 10;
    }
    if (carry) { c[maxlen] = carry; maxlen++; }

    // 去掉前导零
    int L = maxlen;
    while (L > 1 && c[L - 1] == 0) L--;

    // 第一行：输出 n+m
    for (int i = L - 1; i >= 0; i--) cout << c[i];
    cout << endl;

    // 第二行：判断是否回文
    bool pal = true;
    for (int i = 0; i < L; i++) {
        if (c[i] != c[L - 1 - i]) { pal = false; break; }
    }
    cout << (pal ? "Yes" : "No") << endl;
    return 0;
}
