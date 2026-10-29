/*
 * 题目：小杨反转通讯录（S0514P1）
 * 思路：
 * 1. 用数组模拟单向链表：val[i] 存第 i 个节点的值，nxt[i] 存下一个节点的下标，
 *    0 号下标作为空指针（NULL），真正节点从 1 开始编号。
 * 2. 按输入顺序建链：head = 1，第 i 个节点接第 i+1 个节点，最后一个节点的 nxt 为 0。
 * 3. 递归反转：reverse(p) 表示把以 p 为头的链表反转，返回反转后的新头。
 *    递归边界：p == 0 或 nxt[p] == 0 时，只剩 0 个或 1 个节点，直接返回 p。
 *    一般情况：先递归反转 p 后面的部分得到新头 newhead，
 *    此时原来的下一个节点 q = nxt[p] 已经成为反转后链表的尾节点，
 *    于是把 q 的 next 指向 p、p 的 next 置空，返回 newhead。
 * 4. 从新的头节点出发沿 nxt 走一遍，按顺序输出所有节点的值，用空格隔开。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1005;          // 节点数上限 1000，多开一点保险
long long val[MAXN];            // 每个节点的值，范围到 1e9，用 long long 稳妥
int nxt[MAXN];                  // 每个节点的后继下标，0 表示空

/*
 * 递归反转以 p 为头的链表
 * 返回值：反转后的新头节点下标
 */
int reverseList(int p) {
    if (p == 0) return 0;               // 空链表
    if (nxt[p] == 0) return p;          // 只有一个节点，反转后还是它自己
    int newHead = reverseList(nxt[p]);  // 先把后面的一段反转好，拿到新头
    int q = nxt[p];                     // q 是原来的下一个节点，现在是后半段的尾
    nxt[q] = p;                         // 让尾节点指回当前节点
    nxt[p] = 0;                         // 当前节点成为新的尾，后继置空
    return newHead;                     // 新头一路向上传递
}

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> val[i];
    }
    // 建链：第 i 个节点指向第 i+1 个，最后一个指向 0
    for (int i = 1; i <= n; i++) {
        if (i < n) nxt[i] = i + 1;
        else nxt[i] = 0;
    }

    int head = reverseList(1);          // 从 1 号节点开始反转

    // 沿反转后的链表输出
    bool first = true;
    for (int p = head; p != 0; p = nxt[p]) {
        if (!first) cout << " ";
        cout << val[p];
        first = false;
    }
    cout << endl;
    return 0;
}
