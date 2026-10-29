/*
 * 题目：单词倒序（S0521B2）
 * 思路：
 * 1. 把一行单词的顺序颠倒输出，单词内部字母不变。
 * 2. 用 cin >> word 逐个读单词（自动按空格分隔），存进字符串数组。
 * 3. 从最后一个单词往前输出，单词之间补一个空格。
 * 4. 单词数可达 1e5，用字符数组方式存储避免超时。
 */
#include <bits/stdc++.h>
using namespace std;

string w[100005];  // 存所有单词

int main() {
    int cnt = 0;
    while (cin >> w[cnt]) {   // 逐个读入单词
        cnt++;
        if (cnt >= 100005) break;  // 防越界（题目保证不会超）
    }

    // 从后往前输出
    for (int i = cnt - 1; i >= 0; i--) {
        cout << w[i];
        if (i > 0) cout << ' ';
    }
    cout << endl;
    return 0;
}
