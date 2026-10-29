/* 题目：表达式计算器（S0520C6）
 * 思路：
 * 1. 含 +、* 和括号的中缀表达式求值，用两个数组模拟的栈：
 *    数字栈存操作数，运算符栈存 +、*、( ；
 * 2. 从左往右扫描：读到数字就解析完整数压入数字栈；
 *    读到 ( 直接入运算符栈；读到 ) 就不断弹栈计算，直到弹出 ( ；
 * 3. 读到 + 或 * 时，先把运算符栈顶优先级不低于它的运算符全部弹栈计算
 *    （* 的优先级高于 +），再把当前运算符入栈；
 * 4. 扫描结束后把剩余运算符依次弹栈计算，数字栈顶即为答案。
 *    用 long long 存储中间结果。
 */
#include <bits/stdc++.h>
using namespace std;

string expr;             // 输入表达式
long long numStack[100005];   // 数字栈
int numTop = 0;               // 栈顶指针
char opStack[100005];         // 运算符栈
int opTop = 0;                // 栈顶指针

// 弹出一个运算符和两个数字，计算后把结果压回数字栈
void applyOp() {
    char op = opStack[opTop--];
    long long y = numStack[numTop--];  // 先弹出的是右操作数
    long long x = numStack[numTop--];
    long long res;
    if (op == '+') res = x + y;
    else res = x * y;                  // '*'
    numStack[++numTop] = res;
}

// 运算符优先级：* 为 2，+ 为 1
int priority(char op) {
    if (op == '*') return 2;
    return 1;
}

int main() {
    cin >> expr;
    int len = expr.size();
    for (int i = 0; i < len; i++) {
        char ch = expr[i];
        if (ch >= '0' && ch <= '9') {          // 解析完整数字
            long long val = 0;
            while (i < len && expr[i] >= '0' && expr[i] <= '9') {
                val = val * 10 + (expr[i] - '0');
                i++;
            }
            i--;  // for 循环会再 ++，这里回退一位
            numStack[++numTop] = val;
        } else if (ch == '(') {
            opStack[++opTop] = ch;             // 左括号直接入栈
        } else if (ch == ')') {
            while (opTop > 0 && opStack[opTop] != '(')
                applyOp();                     // 一直算到弹出左括号
            opTop--;                           // 弹出 '('
        } else {                               // '+' 或 '*'
            // 栈顶优先级 >= 当前运算符时先算（保证 * 先于 + ）
            while (opTop > 0 && opStack[opTop] != '(' &&
                   priority(opStack[opTop]) >= priority(ch))
                applyOp();
            opStack[++opTop] = ch;
        }
    }
    while (opTop > 0) applyOp();               // 处理剩余运算符
    cout << numStack[numTop] << endl;          // 数字栈顶即结果
    return 0;
}
