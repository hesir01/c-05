#include <bits/stdc++.h>
using namespace std;

/*
思路：
1. 读入两个超大非负整数 a、b（字符串，用空格隔开），位数可达 1000 位。
2. 比较 a 与 b 的大小（先比长度，再逐位比）。
3. 用较大的数减去较小的数做高精度减法：
   - 两数逆序存入数组，逐位相减，不够减则向高位借位；
   - 去掉结果前导零。
4. 若 a >= b 直接输出非负结果；若 a < b 则结果取绝对值并在前面加负号 '-'。
*/

int a[1005], b[1005], c[1005];

// 比较字符串表示的 BigInteger 大小：1 表示 s1>s2，0 相等，-1 表示 s1<s2
int cmp(string s1, string s2) {
    if (s1.length() != s2.length())
        return s1.length() > s2.length() ? 1 : -1;
    for (int i = 0; i < s1.length(); i++) {
        if (s1[i] != s2[i])
            return s1[i] > s2[i] ? 1 : -1;
    }
    return 0;
}

int main() {
    string A, B;
    cin >> A >> B;
    int flag = cmp(A, B); // >=0 结果为正，<0 结果为负
    string big, small;
    if (flag >= 0) { big = A; small = B; }
    else { big = B; small = A; }

    int len1 = big.length(), len2 = small.length();
    for (int i = 0; i < len1; i++) a[i] = big[len1 - 1 - i] - '0';
    for (int i = 0; i < len2; i++) b[i] = small[len2 - 1 - i] - '0';

    for (int i = 0; i < len1; i++) {
        if (a[i] < b[i]) { a[i] += 10; a[i + 1]--; } // 借位
        c[i] = a[i] - b[i];
    }
    int len3 = len1;
    while (len3 > 1 && c[len3 - 1] == 0) len3--; // 去前导零

    if (flag < 0) cout << '-';
    for (int i = len3 - 1; i >= 0; i--) cout << c[i];
    cout << endl;
    return 0;
}
