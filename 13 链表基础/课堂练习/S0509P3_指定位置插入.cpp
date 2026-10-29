/*
 * 题目：指定位置插入（S0509P3）
 * 思路：
 * 1. 定义链表节点 Node，用尾插法支持操作 1 v：维护尾指针 tail，直接接到尾部。
 * 2. 操作 2 k v：k=0 时头插（新节点成为新的头节点）；
 *    k>0 时从 head 出发走 k-1 步找到第 k 个节点 p，让新节点插在 p 之后。
 *    若插入位置是链表末尾（k 等于当前长度），需同时更新尾指针 tail。
 * 3. 所有操作完成后从头到尾遍历输出链表。
 */
#include <bits/stdc++.h>
using namespace std;

// 链表节点
struct Node {
    long long val;  // 节点存储的值
    Node* next;     // 指向下一个节点的指针
};

int main() {
    int m;
    cin >> m;
    Node* head = nullptr;  // 头指针
    Node* tail = nullptr;  // 尾指针，方便尾插
    int len = 0;           // 当前链表长度
    while (m--) {
        int op;
        cin >> op;
        if (op == 1) {
            // 操作 1：尾插法，把 v 插到链表末尾
            long long v;
            cin >> v;
            Node* p = new Node;
            p->val = v;
            p->next = nullptr;
            if (head == nullptr) head = p;  // 空表时新节点也是头节点
            else tail->next = p;
            tail = p;
            len++;
        } else {
            // 操作 2：把 v 插到第 k 个节点之后（k=0 表示插到表头）
            long long k, v;
            cin >> k >> v;
            Node* p = new Node;
            p->val = v;
            if (k == 0) {
                // 头插：新节点成为新的头节点
                p->next = head;
                head = p;
                if (tail == nullptr) tail = p;  // 原来是空表
            } else {
                // 从头走 k-1 步，找到第 k 个节点
                Node* cur = head;
                for (int i = 1; i < k; i++) cur = cur->next;
                // 插到 cur 之后
                p->next = cur->next;
                cur->next = p;
                if (p->next == nullptr) tail = p;  // 插到了末尾，更新尾指针
            }
            len++;
        }
    }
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
