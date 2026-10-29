/* 题目：括号检查员（S0520C3）
 * 思路：
 * 1. 只有一种括号，可用计数器模拟栈：遇到 ( 计数器加 1，遇到 ) 减 1；
 * 2. 从左往右扫描，若某位置计数器变为负数，说明出现多余的 )，输出该位置（从 1 开始）；
 * 3. 扫描结束计数器仍大于 0，说明还有未配对的 (，输出字符串长度加 1；否则输出 Yes。
 */
#include <bits/stdc++.h>
using namespace std;

string str1;  // 输入字符串（避免与 std 冲突不用 s）
int depth;    // 计数器：未配对的 ( 的个数

int main() {
    cin >> str1;
    int len = str1.size();
    for (int i = 0; i < len; i++) {
        if (str1[i] == '(') depth++;      // 左括号入栈
        else depth--;                     // 右括号配对
        if (depth < 0) {                  // 多余的右括号
            cout << i + 1 << endl;        // 位置从 1 开始
            return 0;
        }
    }
    if (depth > 0) cout << len + 1 << endl;  // 还有未配对的左括号
    else cout << "Yes" << endl;
    return 0;
}
