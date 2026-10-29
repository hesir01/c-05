#include <bits/stdc++.h>
using namespace std;

// 思路：
// 1. 读入事件数 n。
// 2. 维护余额 balance（用 long long 防止溢出）和失败取出次数 fail。
// 3. 逐个读入运算符和金额：
//    - '+'：余额加上金额；
//    - '-'：若余额足够则减去，否则失败次数加一（余额不变）。
// 4. 输出最终余额和失败次数。

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    long long balance = 0;
    int fail = 0;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        char op = s[0];
        int x;
        if (s.size() == 1) cin >> x;        // 运算符与数字被空格分开，如 "+ 5"
        else x = stoi(s.substr(1));         // 连写在一起，如 "+5"
        if (op == '+') {
            balance += x;
        } else { // op == '-'
            if (balance >= x) balance -= x;
            else fail++;
        }
    }
    cout << balance << " " << fail << "\n";
    return 0;
}
