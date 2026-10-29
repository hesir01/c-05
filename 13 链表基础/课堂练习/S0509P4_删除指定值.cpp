/*
 * 题目：删除指定值（S0509P4）
 * 思路：
 * 1. 定义链表节点 Node，读入 n 个数用尾插法建表（维护尾指针 tail）。
 * 2. 每次查询给定值 v：从头遍历链表，找到第一个值等于 v 的节点；
 *    若是头节点，直接令 head = head->next；
 *    否则找到它的前驱节点 pre，令 pre->next = 被删节点的 next，再 delete 释放。
 *    找不到该值就不做任何操作。
 * 3. 所有查询结束后从头到尾遍历输出链表（空表输出空行）。
 */
#include <bits/stdc++.h>
using namespace std;

// 链表节点
struct Node {
    long long val;  // 节点存储的值
    Node* next;     // 指向下一个节点的指针
};

int main() {
    int n;
    cin >> n;
    Node* head = nullptr;  // 头指针
    Node* tail = nullptr;  // 尾指针，方便尾插
    // 尾插法建表
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        Node* p = new Node;
        p->val = x;
        p->next = nullptr;
        if (head == nullptr) head = p;
        else tail->next = p;
        tail = p;
    }
    int q;
    cin >> q;
    while (q--) {
        long long v;
        cin >> v;
        // 用前驱指针 pre 配合 cur 找第一个值等于 v 的节点
        Node* pre = nullptr;
        Node* cur = head;
        while (cur != nullptr && cur->val != v) {
            pre = cur;
            cur = cur->next;
        }
        if (cur != nullptr) {  // 找到了，删除 cur
            if (pre == nullptr) head = cur->next;  // 删的是头节点
            else pre->next = cur->next;            // 删的是中间或尾部节点
            delete cur;
        }
        // 没找到就不做任何操作
    }
    // 从头到尾遍历输出
    bool first = true;
    for (Node* p = head; p != nullptr; p = p->next) {
        if (!first) cout << ' ';
        cout << p->val;
        first = false;
    }
    cout << '\n';
    // 释放剩余节点
    while (head != nullptr) {
        Node* t = head;
        head = head->next;
        delete t;
    }
    return 0;
}
