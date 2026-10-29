/*
 * 题目：小杨检测环形跑道（S0514P8）
 * 思路：
 * 1. 用数组模拟单向链表：val[i] 存第 i 个节点的值，nxt[i] 存后继下标，
 *    0 号下标当空指针，真正节点从 1 开始编号。
 * 2. 建链：第 i 个节点指向第 i+1 个；尾节点（第 n 个）的 next 按输入的 p 决定，
 *    p = 0 时置 0（正常的出口），p >= 1 时指向第 p 个节点，从而形成环。
 * 3. Floyd 快慢指针判环：slow 从 head 出发每次走 1 步，fast 每次走 2 步。
 *    循环条件为 fast != 0 且 nxt[fast] != 0（快指针还能走两步）。
 *    若中途 slow == fast，说明两指针相遇，链表有环；若 fast 走到空，说明无环。
 * 4. 无环：输出 N 和链表长度 n；
 *    有环：从相遇点出发，让一个指针沿 nxt 走一圈回到起点，走过的步数就是环长。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;        // 节点数上限 1e5
long long val[MAXN];            // 节点值，范围 1e9
int nxt[MAXN];                  // 后继下标，0 表示空

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> val[i];
    }
    int p;
    cin >> p;

    // 建链：先按顺序连成一条普通链表
    for (int i = 1; i <= n; i++) {
        if (i < n) nxt[i] = i + 1;
        else nxt[i] = 0;
    }
    // 尾节点的 next 指向第 p 个节点（p = 0 表示不指，正常出口）
    if (p >= 1 && p <= n) nxt[n] = p;

    // Floyd 快慢指针判环
    int slow = 1;
    int fast = 1;
    bool hasRing = false;
    while (fast != 0 && nxt[fast] != 0) {
        slow = nxt[slow];               // 慢指针走 1 步
        fast = nxt[nxt[fast]];          // 快指针走 2 步
        if (slow == fast) {             // 相遇即有环
            hasRing = true;
            break;
        }
    }

    if (!hasRing) {
        // 无环：输出 N 与链表长度
        cout << "N" << endl;
        cout << n << endl;
    } else {
        // 有环：从相遇点绕一圈数出环上节点个数
        int len = 1;
        int q = nxt[slow];
        while (q != slow) {
            q = nxt[q];
            len = len + 1;
        }
        cout << "Y" << endl;
        cout << len << endl;
    }
    return 0;
}
