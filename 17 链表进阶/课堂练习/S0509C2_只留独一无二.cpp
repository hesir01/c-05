/*
 * 题目：只留独一无二（S0509C2）
 * 思路：
 * 1. 用尾插法建表（编号已按升序排好，相同编号会挨在一起）。
 * 2. 加一个哑结点 dummy，让 pre 指向"已保留部分的末尾"，cur 指向当前节点：
 *    - cur 和下一个节点值相同 → 这段全重复，用 while 跳过整段，pre 直接接后面；
 *    - cur 和下一个值不同 → cur 只出现一次，保留，pre、cur 一起后移。
 * 3. 从 dummy.next 输出；为空输出 EMPTY。
 */
#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long val;   // 编号
    Node* next;      // 下一个节点
};

Node* head = nullptr;   // 表头
Node* tail = nullptr;   // 表尾

// 尾插：把 x 接到链表末尾
void pushBack(long long x) {
    Node* p = new Node;
    p->val = x;
    p->next = nullptr;
    if (head == nullptr) head = p;
    else tail->next = p;
    tail = p;
}

// 打印链表（从 h 开始，空则输出 EMPTY）
void printList(Node* h) {
    if (h == nullptr) {
        cout << "EMPTY\n";
        return;
    }
    Node* p = h;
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
        pushBack(x);
    }

    // 哑结点：删头也变成普通操作
    Node dummy;
    dummy.val = 0;
    dummy.next = head;
    Node* pre = &dummy;       // 已保留部分的末尾
    Node* cur = dummy.next;   // 当前节点
    while (cur != nullptr) {
        if (cur->next != nullptr && cur->next->val == cur->val) {
            long long v = cur->val;                                   // 这段重复的值
            while (cur != nullptr && cur->val == v) cur = cur->next;  // 跳过整段重复
            pre->next = cur;                                          // 删掉整段
        } else {
            pre = cur;         // cur 只出现一次，保留
            cur = cur->next;
        }
    }

    printList(dummy.next);
    return 0;
}
