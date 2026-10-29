/*
 * 题目：简易文本编辑器（S0510B3）
 * 思路：
 * 1. 用双向链表存文本，另设一个头哨兵节点（不存字符），
 *    这样"光标前一个节点"永远存在，左边界不用特判。
 * 2. 维护指针 cur = 光标前一个节点；初始时光标在最左，cur 指向哨兵。
 * 3. 四种指令：
 *    - I c：在 cur 后面插入新节点（新节点的 next 接 cur->next），再 cur = 新节点；
 *    - L：若 cur 不是哨兵，cur = cur->prev（光标左移）；
 *    - R：若 cur->next 存在，cur = cur->next（光标右移）；
 *    - B：若 cur 不是哨兵，摘除 cur 节点，再 cur = 它原来的前驱。
 * 4. 最后从哨兵的 next 出发顺序输出全部字符。
 */
#include <bits/stdc++.h>
using namespace std;

/* 双向链表节点：ch 存字符 */
struct Node {
    char ch;
    Node* prev;
    Node* next;
    Node(char c = 0) : ch(c), prev(NULL), next(NULL) {}
};

int q;          // 指令条数
Node* headSentinel = new Node();    // 头哨兵节点，不存字符

int main() {
    scanf("%d", &q);
    Node* cur = headSentinel;       // cur = 光标前一个节点，初始光标在最左
    while (q--) {
        char op[5];
        scanf("%s", op);
        if (op[0] == 'I') {
            // 1. 插入：读入字符 c，插到 cur 后面
            char buf[5];
            scanf("%s", buf);
            Node* p = new Node(buf[0]);
            p->next = cur->next;    // 新节点接上原后继
            p->prev = cur;
            if (cur->next != NULL) cur->next->prev = p;  // 原后继的 prev 改指新节点
            cur->next = p;
            cur = p;                // 光标移到 c 的后面
        } else if (op[0] == 'L') {
            // 2. 光标左移一格：cur 退回它的前驱（在最左则忽略）
            if (cur != headSentinel) cur = cur->prev;
        } else if (op[0] == 'R') {
            // 3. 光标右移一格：cur 前进到它的后继（在最右则忽略）
            if (cur->next != NULL) cur = cur->next;
        } else {
            // 4. 删除光标前一个字符：即删除 cur 节点（在最左则忽略）
            if (cur != headSentinel) {
                Node* oldPrev = cur->prev;  // 先记住前驱
                oldPrev->next = cur->next;
                if (cur->next != NULL) cur->next->prev = oldPrev;
                delete cur;
                cur = oldPrev;      // 光标退回到被删字符的前面
            }
        }
    }
    // 5. 从哨兵后第一个节点开始顺序输出全文
    for (Node* p = headSentinel->next; p != NULL; p = p->next) printf("%c", p->ch);
    printf("\n");
    return 0;
}
