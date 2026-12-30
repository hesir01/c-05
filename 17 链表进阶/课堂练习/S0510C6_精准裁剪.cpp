/*
 * 题目：精准裁剪（S0510C6）
 * 思路：
 * 1. 建双向链表并在最前面加头哨兵，这样第 l 颗珠子的前驱一定存在。
 * 2. 先把指针 pre 移到第 l 颗珠子的前一个节点，再把指针 aft 移到第 r 颗珠子的后一个节点。
 * 3. 剪掉区间：pre->next = aft；若 aft 存在则 aft->prev = pre，
 *    中间 [l, r] 的节点整体脱离链表。
 * 4. 正序输出：从哨兵的 next 沿 next 走到尾；逆序输出：从表尾沿 prev 走到头。
 *    若一颗不剩（哨兵的 next 为 NULL），两行都输出 EMPTY。
 */
#include <bits/stdc++.h>
using namespace std;

/* 双向链表节点：val 存珠子价值 */
struct Node {
    int val;
    Node* prev;
    Node* next;
    Node(int v = 0) : val(v), prev(NULL), next(NULL) {}
};

int n, l, r;    // n 颗珠子，剪掉第 l 到第 r 颗
Node* headSentinel = new Node();    // 头哨兵节点
Node* tailList = NULL;              // 表尾指针

int main() {
    scanf("%d %d %d", &n, &l, &r);
    // 1. 尾插法建双向链表（哨兵不算在内）
    Node* cur = headSentinel;
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        Node* p = new Node(x);
        cur->next = p;
        p->prev = cur;
        cur = p;
        tailList = p;
    }
    // 2. pre 移到第 l 颗珠子的前驱：从哨兵走 l-1 步
    Node* pre = headSentinel;
    for (int i = 1; i < l; i++) pre = pre->next;
    // aft 移到第 r 颗珠子的后继：从 pre->next（第 l 颗）走 r-l+1 步
    Node* aft = pre->next;
    for (int i = l; i <= r; i++) aft = aft->next;
    // 3. 剪掉区间 [l, r]：前后两段直接接起来
    pre->next = aft;
    if (aft != NULL) aft->prev = pre;
    // 若剪掉的是尾部，需更新表尾指针
    if (aft == NULL) tailList = pre == headSentinel ? NULL : pre;
    // 4. 正序输出剩余珠子
    if (headSentinel->next == NULL) {
        printf("EMPTY\n");
    } else {
        for (Node* p = headSentinel->next; p != NULL; p = p->next) {
            printf("%d", p->val);
            if (p->next != NULL) printf(" ");
        }
        printf("\n");
    }
    // 5. 逆序输出剩余珠子：从表尾沿 prev 走
    if (tailList == NULL) {
        printf("EMPTY\n");
    } else {
        for (Node* p = tailList; p != headSentinel; p = p->prev) {
            printf("%d", p->val);
            if (p->prev != headSentinel) printf(" ");
        }
        printf("\n");
    }
    return 0;
}
