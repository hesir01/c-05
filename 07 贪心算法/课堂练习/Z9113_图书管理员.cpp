#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、每本书有编码，读者有“需求码”（长度为 len）。书编码恰好以需求码结尾即符合要求。
2、判断方法：取 10^len 为模数，若 书编码 % 10^len == 需求码，则结尾匹配。
3、对每个读者，遍历所有书，收集匹配中的最小编码；没有则输出 -1。
*/
long long n, q, i, j, book[1005], len, need, mod, ans;

int main() {
    cin >> n >> q;
    for (i = 0; i < n; i++) cin >> book[i];
    for (i = 0; i < q; i++) {
        cin >> len >> need;
        mod = 1;
        for (j = 0; j < len; j++) mod *= 10;   // 10^len
        ans = -1;
        for (j = 0; j < n; j++)
            if (book[j] % mod == need) {        // 结尾匹配
                if (ans == -1 || book[j] < ans) ans = book[j];
            }
        cout << ans << endl;
    }
    return 0;
}
