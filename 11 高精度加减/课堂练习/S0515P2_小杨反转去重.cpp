#include <bits/stdc++.h>
using namespace std;

/*
思路：
1. 读入 n 个编号存入数组 a。
2. 反转名单：把 a 从后往前复制到 rev，即 rev 为反转后的名单，先整体输出 rev。
3. 去重：对 rev 从左到右扫描，对每个编号检查它是否在更前面出现过，
   只保留第一次出现的编号，输出去重后的名单。
*/

int a[1005], rev[1005];

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];

    // 反转：rev 即反转名单
    for (int i = 0; i < n; i++) rev[i] = a[n - 1 - i];

    // 第一行：输出反转后的完整名单
    for (int i = 0; i < n; i++) {
        if (i) cout << ' ';
        cout << rev[i];
    }
    cout << endl;

    // 第二行：去重（保留第一次出现）
    cout << rev[0];
    for (int i = 1; i < n; i++) {
        bool dup = false;
        for (int j = 0; j < i; j++) {
            if (rev[i] == rev[j]) { dup = true; break; }
        }
        if (!dup) cout << ' ' << rev[i];
    }
    cout << endl;
    return 0;
}
