/*
 * 题目：队伍调整（S0509E2）
 * 思路：
 * 1. 定义链表节点 Node，读入 n 个编号用尾插法建表。
 * 2. 三指针迭代法反转整条链表（prev、cur、nxt 依次后移），反转后更新头指针。
 * 3. 每次删除操作给定 v：用前驱指针 pre 配合 cur 从头找第一个值等于 v 的节点；
 *    若是头节点直接 head = head->next，否则 pre->next = cur->next，然后 delete；
 *    找不到就不操作。
 * 4. 输出最终队伍；若已空输出 empty。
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
    // 第一步：三指针迭代反转整条链表
    Node* prev = nullptr;
    Node* cur = head;
    while (cur != nullptr) {
        Node* nxt = cur->next;  // 先保存下一个节点
        cur->next = prev;       // 指回前驱
        prev = cur;
        cur = nxt;
    }
    head = prev;  // 反转后的新头节点
    // 第二步：q 次按值删除（删第一个等于 v 的节点）
    int q;
    cin >> q;
    while (q--) {
        long long v;
        cin >> v;
        Node* pre = nullptr;
        Node* c = head;
        while (c != nullptr && c->val != v) {
            pre = c;
            c = c->next;
        }
        if (c != nullptr) {  // 找到，删除
            if (pre == nullptr) head = c->next;  // 删的是头节点
            else pre->next = c->next;
            delete c;
        }
    }
    // 输出结果
    if (head == nullptr) {
        cout << "empty" << '\n';
    } else {
        bool first = true;
        for (Node* p = head; p != nullptr; p = p->next) {
            if (!first) cout << ' ';
            cout << p->val;
            first = false;
        }
        cout << '\n';
    }
    // 释放所有节点
    while (head != nullptr) {
        Node* t = head;
        head = head->next;
        delete t;
    }
    return 0;
}
