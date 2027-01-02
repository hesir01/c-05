// 思路：布尔数组标记出圈，循环绕圈报数
// 1. n 个人编号 1..n 围成一圈，从编号 1 开始报数，报到 m 的人出圈，
//    下一位重新从 1 开始报数，要求输出出圈顺序；下标从 1 开始。
// 2. out[i] 表示第 i 人是否已出圈，pos 为当前报数位置（1..n）。
// 3. 从 pos 开始绕圈（pos = pos % n + 1），跳过已出圈的人累计报数 cnt，
//    数到 m 时输出 pos、标记 out[pos] = true，然后从下一位继续。
// 4. 重复 n 次直到所有人出圈，n <= 100，直接模拟即可。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    vector<bool> out(n + 1, false);   // out[1..n]，true 表示已出圈
    int pos = 1;                      // 当前报数位置，从编号 1 开始
    int left = n;                     // 尚未出圈的人数
    bool first = true;
    while (left > 0) {
        int cnt = 0;
        while (true) {
            if (!out[pos]) {
                cnt++;                // 未出圈的人报一次数
            }
            if (cnt == m) {
                break;                // 报到 m，当前 pos 出圈
            }
            pos = pos % n + 1;        // 绕圈走到下一位
        }
        out[pos] = true;
        left--;
        if (!first) {
            cout << " ";
        }
        cout << pos;                  // 记录出圈顺序
        first = false;
        pos = pos % n + 1;            // 从出圈者的下一位重新报数
    }
    cout << "\n";
    return 0;
}
