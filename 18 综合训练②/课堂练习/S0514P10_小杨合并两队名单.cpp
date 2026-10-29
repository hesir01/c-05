/*
 * 题目：小杨合并两队名单（S0514P10）
 * 思路：
 * 1. 两份名单都已经升序（非降序），可以用归并的双指针思想一次扫完，不能用 sort。
 * 2. 用两个数组 a[]、b[] 分别存两份名单，下标 i 指向 a 的当前位置、j 指向 b 的当前位置。
 * 3. 每次比较 a[i] 与 b[j]：
 *    若 a[i] <= b[j]（相等时先取第一份的），输出并让 i 后移一位；
 *    否则输出 b[j] 并让 j 后移一位。
 * 4. 当其中一份取完后，把另一份剩下的元素依次输出。
 *    每两个数之间输出一个空格，行末换行。数据范围 1e5，用全局数组避免爆栈。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;        // 单份名单的人数上限 1e5
long long a[MAXN];              // 第一份名单
long long b[MAXN];              // 第二份名单

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    int m;
    cin >> m;
    for (int j = 1; j <= m; j++) {
        cin >> b[j];
    }

    int i = 1;                  // 指向第一份名单的当前位置
    int j = 1;                  // 指向第二份名单的当前位置
    bool first = true;          // 控制空格输出

    // 双指针归并：两边都还有元素时，取较小的那个
    while (i <= n && j <= m) {
        long long take;
        if (a[i] <= b[j]) {     // 相等时先取第一份，保证答案唯一
            take = a[i];
            i = i + 1;
        } else {
            take = b[j];
            j = j + 1;
        }
        if (!first) cout << " ";
        cout << take;
        first = false;
    }
    // 第一份还有剩余
    while (i <= n) {
        if (!first) cout << " ";
        cout << a[i];
        first = false;
        i = i + 1;
    }
    // 第二份还有剩余
    while (j <= m) {
        if (!first) cout << " ";
        cout << b[j];
        first = false;
        j = j + 1;
    }
    cout << endl;
    return 0;
}
