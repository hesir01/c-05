/*
 * 题目：双向点名（S0510P1）
 * 思路：
 * 1. 按报到顺序用尾插法建立一条双向链表，每个节点存编号，并维护 prev 和 next 指针。
 * 2. 正序点名：从表头沿 next 指针逐个输出编号，直到 NULL。
 * 3. 逆序点名：从表尾沿 prev 指针逐个输出编号，直到 NULL。
 * 4. 建表时同时记录头指针和尾指针，方便两个方向出发。
 */
#include <bits/stdc++.h>
using namespace std;

/* 双向链表节点：val 存编号，prev 指向前驱，next 指向后继 */
struct Node {
    int val;
    Node* prev;
    Node* next;
    Node(int v) : val(v), prev(NULL), next(NULL) {}
};

int n;      // 学生人数
Node* headList = NULL;  // 表头指针（全局变量避免与 std 冲突，故加后缀）
Node* tailList = NULL;  // 表尾指针

int main() {
    scanf("%d", &n);
    // 1. 尾插法建双向链表：新节点接到表尾，再更新尾指针
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        Node* p = new Node(x);
        if (headList == NULL) {
            // 链表为空，新节点既是头也是尾
            headList = p;
            tailList = p;
        } else {
            // 接到表尾：旧尾的 next 指向新节点，新节点的 prev 指向旧尾
            tailList->next = p;
            p->prev = tailList;
            tailList = p;
        }
    }
    // 2. 正序点名：从头沿 next 走到尾
    for (Node* p = headList; p != NULL; p = p->next) {
        printf("%d", p->val);
        if (p->next != NULL) printf(" ");
    }
    printf("\n");
    // 3. 逆序点名：从尾沿 prev 走到头
    for (Node* p = tailList; p != NULL; p = p->prev) {
        printf("%d", p->val);
        if (p->prev != NULL) printf(" ");
    }
    printf("\n");
    return 0;
}
