#include <bits/stdc++.h>
using namespace std;

/*
思路：
1. 读入两个大整数 A、B（字符串），位数可达 1000 位。
2. 先比较 A 与 B 的大小：
   - 长度更长的数更大；
   - 长度相同则从左到右逐位比较。
3. 用较大的数减去较小的数：
   - 两个数都逆序存入 int 数组（低位在下标 0）；
   - 逐位相减，若当前位不够减，则向高位借位（本位加 10，高位减 1）；
   - 结果可能带前导零，输出前去掉。
4. 若 A < B，则结果为负，在前面输出一个负号 '-'。
*/

int a[1005], b[1005], c[1005];

// 比较字符串表示的两个非负整数大小
// 返回 1 表示 s1 > s2；0 表示相等；-1 表示 s1 < s2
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
    int flag = cmp(A, B); // >=0 表示 A>=B（结果为正），<0 表示 A<B（结果为负）
    string big, small;
    if (flag >= 0) { big = A; small = B; }
    else { big = B; small = A; }

    int len1 = big.length(), len2 = small.length();
    // 逆序存 big 与 small
    for (int i = 0; i < len1; i++) a[i] = big[len1 - 1 - i] - '0';
    for (int i = 0; i < len2; i++) b[i] = small[len2 - 1 - i] - '0';

    // 大减小，逐位相减并借位
    for (int i = 0; i < len1; i++) {
        if (a[i] < b[i]) { a[i] += 10; a[i + 1]--; } // 向高位借位
        c[i] = a[i] - b[i];
    }
    // 去掉前导零
    int len3 = len1;
    while (len3 > 1 && c[len3 - 1] == 0) len3--;

    if (flag < 0) cout << '-'; // 结果为负
    for (int i = len3 - 1; i >= 0; i--) cout << c[i];
    cout << endl;
    return 0;
}
