/*
 * 题目：链表反转（S0509H2）
 * 思路：
 * 1. 定义链表节点 Node，读入 n 个数用尾插法建表。
 * 2. 三指针迭代反转法：维护 prev（前驱，初始为空）、cur（当前节点）、nxt（先保存下一个节点）。
 *    每次让 cur->next 指回 prev，然后 prev、cur 依次后移，直到 cur 走完。
 * 3. 反转结束后 prev 就是新的头节点，从头到尾遍历输出。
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
    // 三指针迭代反转
    Node* prev = nullptr;  // 已反转部分的头
    Node* cur = head;      // 当前待反转的节点
    while (cur != nullptr) {
        Node* nxt = cur->next;  // 先保存下一个节点
        cur->next = prev;       // 当前节点指回前驱，完成反转
        prev = cur;             // prev 前移
        cur = nxt;              // cur 前移
    }
    head = prev;  // 反转后 prev 就是新的头节点
    // 从头到尾遍历输出
    bool first = true;
    for (Node* p = head; p != nullptr; p = p->next) {
        if (!first) cout << ' ';
        cout << p->val;
        first = false;
    }
    cout << '\n';
    // 释放所有节点
    while (head != nullptr) {
        Node* t = head;
        head = head->next;
        delete t;
    }
    return 0;
}
