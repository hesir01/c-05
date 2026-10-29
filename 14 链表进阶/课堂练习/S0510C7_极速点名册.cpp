/*
 * 题目：极速点名册（S0510C7）
 * 思路：
 * 1. 用双向链表存名单，并开一个"学号 -> 节点地址"的映射数组 pos，
 *    学号 x 的节点地址记在 pos[x]，这样按学号找节点是 O(1)。
 * 2. 插入 1 x y：取出 pos[x]，新节点插在它后面（修改两个 next、两个 prev），
 *    并记 pos[y] = 新节点。
 * 3. 删除 2 x：取出 pos[x]，让前驱的 next 指向后继、后继的 prev 指向前驱，
 *    从链表摘除该节点并释放。
 * 4. 最终从表头沿 next 顺序输出剩余学号。
 */
#include <bits/stdc++.h>
using namespace std;

/* 双向链表节点：val 存学号 */
struct Node {
    int val;
    Node* prev;
    Node* next;
    Node(int v = 0) : val(v), prev(NULL), next(NULL) {}
};

const int MAXID = 1000005;  // 学号最大 1e6
int n, q;                   // 初始人数与指令数
Node* pos[MAXID];           // pos[x] = 学号 x 对应的节点地址，实现 O(1) 定位
Node* headSentinel = new Node();    // 头哨兵，简化插入删除

int main() {
    scanf("%d %d", &n, &q);
    // 1. 建初始双向链表（哨兵 -> 学号1 -> 学号2 -> ...）
    Node* cur = headSentinel;
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        Node* p = new Node(x);
        cur->next = p;
        p->prev = cur;
        cur = p;
        pos[x] = p;     // 记录学号对应节点
    }
    // 2. 逐条处理指令
    while (q--) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            // 插入：在学号 x 后面插入学号 y
            int x, y;
            scanf("%d %d", &x, &y);
            Node* px = pos[x];      // O(1) 找到 x 的节点
            Node* py = new Node(y);
            py->next = px->next;    // 新节点接上 x 的原后继
            py->prev = px;
            if (px->next != NULL) px->next->prev = py;
            px->next = py;
            pos[y] = py;            // 登记新学号
        } else {
            // 删除：移除学号 x 的节点
            int x;
            scanf("%d", &x);
            Node* px = pos[x];      // O(1) 找到 x 的节点
            px->prev->next = px->next;      // 前驱跳过 x
            if (px->next != NULL) px->next->prev = px->prev;  // 后继回指前驱
            delete px;              // 释放节点
            pos[x] = NULL;
        }
    }
    // 3. 从头顺序输出最终名单
    for (Node* p = headSentinel->next; p != NULL; p = p->next) {
        printf("%d", p->val);
        if (p->next != NULL) printf(" ");
    }
    printf("\n");
    return 0;
}
