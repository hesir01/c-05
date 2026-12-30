/*
 * 题目：链表反转（S0509H2）
 * 思路：
 * 1. 定义链表节点 Node，读入 n 个数用尾插法建表。
 * 2. 三指针迭代反转：prev（前驱）、cur（当前）、nxt（先存下一个）；
 *    每次让 cur->next 指回 prev，再让 prev、cur 依次后移。
 * 3. 反转结束后 prev 就是新头节点，从头到尾遍历输出。
 */
#include <bits/stdc++.h>
using namespace std;

// 链表节点
struct Node {
    long long val;  // 节点存储的值
    Node* next;     // 指向下一个节点的指针
};

Node* head = nullptr;  // 头指针
Node* tail = nullptr;  // 尾指针，方便尾插

// 尾插：把 x 接到链表末尾
void pushBack(long long x) {
    Node* p = new Node;
    p->val = x;
    p->next = nullptr;
    if (head == nullptr) head = p;
    else tail->next = p;
    tail = p;
}

// 三指针反转：整条链表方向掉头
void reverseList() {
    Node* prev = nullptr;  // 已反转部分的头
    Node* cur = head;      // 当前待反转的节点
    while (cur != nullptr) {
        Node* nxt = cur->next;  // 先保存下一个节点
        cur->next = prev;       // 当前节点指回前驱
        prev = cur;             // prev 前移
        cur = nxt;              // cur 前移
    }
    head = prev;  // 反转后 prev 就是新的头节点
}

// 遍历：从头到尾输出（每个数后跟一个空格）
void printList() {
    Node* p = head;
    while (p != nullptr) {
        cout << p->val << ' ';
        p = p->next;
    }
    cout << '\n';
}

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        pushBack(x);  // 尾插建表
    }
    reverseList();  // 反转
    printList();
    return 0;
}
