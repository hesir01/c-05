/*
 * 题目：超大数的进制转换（S0516C6）
 * 思路：
 * 1. 把 1000 位以内的十进制大数转成 k 进制（2 <= k <= 16）。
 * 2. 反复「高精度除以小整数 k」：
 *    从最高位除起，cur = 余数 * 10 + 当前位，商的这一位是 cur / k，余数是 cur % k；
 *    每轮除法得到的余数记录下来，把商作为新的大数，直到商为 0。
 * 3. 余数序列从后往前就是 k 进制结果；超过 9 的余数用大写字母 A~F。
 * 4. 特判：大数为 0 时直接输出 0。
 */
#include <bits/stdc++.h>
using namespace std;

string s;          // 大数 a
long long k;       // 目标进制
char digit[16] = {'0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};

int main() {
    cin >> s >> k;

    if (s == "0") {          // 特判 0
        cout << 0 << endl;
        return 0;
    }

    string ans = "";         // 收集余数（低位在前）
    while (s != "0") {
        // 一轮高精度除法：s ÷ k，得商（存回 s）和余数
        string quo = "";
        long long remain = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            long long cur = remain * 10 + (s[i] - '0');
            quo += (char)('0' + cur / k);
            remain = cur % k;
        }
        ans += digit[remain];        // 记录本轮余数
        // 商去掉前导零
        int st = 0;
        while (st < (int)quo.size() - 1 && quo[st] == '0') st++;
        s = quo.substr(st);
    }

    // 余数从后往前输出
    for (int i = (int)ans.size() - 1; i >= 0; i--) cout << ans[i];
    cout << endl;
    return 0;
}
