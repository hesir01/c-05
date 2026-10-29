// 题目：字母频率
// 思路：
// 1. 读入一整行文本（可能含空格），逐字符扫描。
// 2. 用一个长度为 26 的计数数组统计每个小写字母出现的次数。
// 3. 遍历 26 个字母，找出出现次数最多的字母；
//    若出现次数相同，则取字典序最小的（即下标小的）。
// 4. 若没有任何小写字母，输出 NONE；否则输出“字母 次数”。

#include <bits/stdc++.h>
using namespace std;

int cnt[26]; // 计数数组，cnt[0] 对应 'a'，cnt[25] 对应 'z'

int main() {
    string s;
    getline(cin, s); // 整行读入，保留空格

    // 步骤 1+2：统计小写字母
    for (char c : s) {
        if (c >= 'a' && c <= 'z') {
            cnt[c - 'a']++;
        }
    }

    // 步骤 3：寻找出现次数最多、字典序最小的字母
    int maxCnt = 0;      // 最大出现次数
    int best = -1;       // 对应字母下标，初始为无效值
    for (int i = 0; i < 26; i++) {
        if (cnt[i] > maxCnt) {
            maxCnt = cnt[i];
            best = i;
        }
        // 出现次数相等时，由于 i 从小到大遍历，较小的下标自然被保留，
        // 因此无需额外处理并列情况。
    }

    // 步骤 4：输出结果
    if (best == -1) {
        cout << "NONE" << endl;
    } else {
        cout << char('a' + best) << " " << maxCnt << endl;
    }

    return 0;
}
