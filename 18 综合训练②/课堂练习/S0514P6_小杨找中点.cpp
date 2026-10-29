/*
 * 题目：小杨找中点（S0514P6）
 * 思路：
 * 1. 用数组模拟单向链表：val[i] 存第 i 个节点的值，nxt[i] 存后继下标，
 *    0 号下标当空指针，真正节点从 1 开始编号。
 * 2. 按输入顺序建链，第 n 个节点的 nxt 置 0。
 * 3. 快慢指针找中点：慢指针 slow 每次走 1 步，快指针 fast 每次走 2 步，
 *    循环条件是快指针还能走一步（nxt[fast] != 0），
 *    这样走完后：
 *      - n 为奇数时 slow 停在正中间第 (n+1)/2 个；
 *      - n 为偶数时 slow 停在第 n/2+1 个，正好是后半段第一个。
 *    注意 fast 可能先走到空（下标 0），此时 nxt[0] 也是 0，循环会自然结束。
 * 4. 用 cnt 记录 slow 当前位置编号（从 1 开始），输出 val[slow] 和 cnt。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;        // 节点数上限 1e5
long long val[MAXN];            // 节点值，可能到 1e9，也有负数，用 long long
int nxt[MAXN];                  // 后继下标，0 表示空

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> val[i];
    }
    // 建链
    for (int i = 1; i <= n; i++) {
        if (i < n) nxt[i] = i + 1;
        else nxt[i] = 0;
    }

    int slow = 1;               // 慢指针从第 1 个节点出发
    int fast = 1;               // 快指针也从第 1 个节点出发
    int pos = 1;                // 慢指针当前所在的编号

    // 快指针只要还能往前走一步，就快指针走 2 步、慢指针走 1 步
    while (nxt[fast] != 0) {
        slow = nxt[slow];
        fast = nxt[nxt[fast]];
        pos = pos + 1;
    }

    cout << val[slow] << endl;  // 第一行：中点节点的值
    cout << pos << endl;        // 第二行：中点节点的位置编号
    return 0;
}
