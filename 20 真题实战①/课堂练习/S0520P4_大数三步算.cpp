/* 题目：大数三步算（S0520P4）
 * 思路：
 * 1. 数字可达 1000 位，无法用 long long 存储，用字符串读入三个大整数；
 * 2. 第一步：字符串加法计算 a + b（从个位对齐逐位相加，处理进位）；
 * 3. 第二步：字符串减法计算 (a+b) - c（题目保证结果非负，从个位逐位相减，不够减向高位借 1）；
 * 4. 第三步：去掉结果的前导零后输出。
 */
#include <bits/stdc++.h>
using namespace std;

string a, b, c;   // 三个大整数（字符串形式）
string sumStr;    // a + b 的结果
string ansStr;    // 最终结果

// 大整数加法：返回 x + y
string addBig(string x, string y) {
    string res = "";
    int i = x.size() - 1, j = y.size() - 1, carry = 0;  // 从个位开始
    while (i >= 0 || j >= 0 || carry > 0) {
        int s = carry;
        if (i >= 0) s += x[i--] - '0';
        if (j >= 0) s += y[j--] - '0';
        res += (char)('0' + s % 10);  // 当前位
        carry = s / 10;               // 进位
    }
    // 反转得到正常顺序
    string out = "";
    for (int k = res.size() - 1; k >= 0; k--) out += res[k];
    return out;
}

// 大整数减法：返回 x - y（保证 x >= y）
string subBig(string x, string y) {
    string res = "";
    int i = x.size() - 1, j = y.size() - 1, borrow = 0;  // 从个位开始
    while (i >= 0) {
        int s = x[i--] - '0' - borrow;
        if (j >= 0) s -= y[j--] - '0';
        if (s < 0) {  // 不够减，向高位借 1
            s += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        res += (char)('0' + s);
    }
    // 反转并去掉前导零
    string out = "";
    int k = res.size() - 1;
    while (k > 0 && res[k] == '0') k--;  // 保留至少一位
    for (; k >= 0; k--) out += res[k];
    return out;
}

int main() {
    cin >> a >> b >> c;
    sumStr = addBig(a, b);        // 第一步：a + b
    ansStr = subBig(sumStr, c);   // 第二步：(a+b) - c
    cout << ansStr << endl;       // 第三步：输出（subBig 内已去前导零）
    return 0;
}
