/*
 * 题目：删数字（S0521C6）
 * 思路：
 * 1. 删恰好 k 个字符使剩余数字串表示的数最小（顺序不变）。
 * 2. 贪心（单调栈思想，用数组模拟栈）：
 *    从左往右扫每个数字，若「栈顶比当前数字大」且还能删（k>0），
 *    就把栈顶弹掉——删掉一个「大数在高位的数字」会让数变小。
 * 3. 扫完后若 k 仍有剩（数字串此时单调不减），从末尾继续删最大的。
 * 4. 最后去掉前导零；若删成空串输出 0。
 */
#include <bits/stdc++.h>
using namespace std;

char stk[100005];  // 数组模拟栈
int top = 0;       // 栈顶指针（栈内元素个数）

int main() {
    string s;
    int k;
    cin >> s >> k;

    // 1. 扫描每个数字，维护栈内递增
    for (int i = 0; i < (int)s.size(); i++) {
        char c = s[i];
        // 栈顶比当前大且还能删：弹出（删掉它让更小的数字顶到高位）
        while (top > 0 && k > 0 && stk[top - 1] > c) {
            top--;
            k--;
        }
        stk[top++] = c;
    }
    // 2. k 还有剩：此时栈内从底到顶递增，从末尾（最大位值）继续删
    while (k > 0 && top > 0) {
        top--;
        k--;
    }

    // 3. 去前导零
    int st = 0;
    while (st < top - 1 && stk[st] == '0') st++;

    // 4. 输出（空串输出 0）
    if (top == 0) {
        cout << 0 << endl;
    } else {
        for (int i = st; i < top; i++) cout << stk[i];
        cout << endl;
    }
    return 0;
}
