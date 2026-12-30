/*
 * 题目：车厢重组（S0510C4）
 * 思路：
 * 1. 建一条单链表存车厢，并在最前面加一个头哨兵节点，
 *    这样第 l 节车厢的前驱节点一定存在，方便区间反转。
 * 2. 对每条指令 l r：先把哨兵向后走 l-1 步得到 pre（区间前一个节点）。
 * 3. 用"头插搬家法"反转区间：cur = pre->next 是区间第一个节点，
 *    重复 r-l 次——把 cur 的后继节点摘下来插到 pre 后面，区间就逐个颠倒。
 * 4. q 条指令处理完后，从哨兵的 next 出发顺序输出车厢编号。
 */
#include <bits/stdc++.h>
using namespace std;

/* 单链表节点：val 存车厢编号 */
struct Node {
    int val;
    Node* next;
    Node(int v = 0) : val(v), next(NULL) {}
};

int n, q;   // n 节车厢，q 条指令
Node* headSentinel = new Node();    // 头哨兵节点

int main() {
    scanf("%d %d", &n, &q);
    // 1. 建单链表：哨兵 -> a1 -> a2 -> ... -> an
    Node* tail = headSentinel;
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        tail->next = new Node(x);
        tail = tail->next;
    }
    // 2. 逐条处理反转指令
    while (q--) {
        int l, r;
        scanf("%d %d", &l, &r);
        // pre 先移到第 l 节车厢的前一个节点：从哨兵走 l-1 步
        Node* pre = headSentinel;
        for (int i = 1; i < l; i++) pre = pre->next;
        Node* cur = pre->next;      // 区间内当前的第一个节点
        // 3. 头插搬家法：执行 r-l 次，每次把 cur 的后继搬到区间最前面
        for (int i = 0; i < r - l; i++) {
            Node* move = cur->next; // 待搬移的节点
            cur->next = move->next; // 先把 move 从原位置摘下
            move->next = pre->next; // move 插到 pre 后面（区间新的最前面）
            pre->next = move;
        }
    }
    // 4. 输出最终车厢顺序
    for (Node* p = headSentinel->next; p != NULL; p = p->next) {
        printf("%d", p->val);
        if (p->next != NULL) printf(" ");
    }
    printf("\n");
    return 0;
}
