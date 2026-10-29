/*
 * 题目：倒数第 k 个伙伴（S0509C3）
 * 思路：
 * 1. 定义链表节点 Node，读入 n 个编号用尾插法建表。
 * 2. 先遍历一遍链表求出长度 len（链表只能从头沿指针走）。
 * 3. 每次询问给 k：倒数第 k 个就是正数第 len-k+1 个，
 *    从 head 出发走 len-k 步即可到达该节点，输出它的值。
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
    // 先遍历一遍求出链表长度
    int len = 0;
    for (Node* p = head; p != nullptr; p = p->next) len++;
    // 处理 q 次询问
    int q;
    cin >> q;
    while (q--) {
        int k;
        cin >> k;
        // 倒数第 k 个 = 正数第 len-k+1 个，从头走 len-k 步
        Node* p = head;
        for (int i = 0; i < len - k; i++) p = p->next;
        cout << p->val << '\n';
    }
    // 释放所有节点
    while (head != nullptr) {
        Node* t = head;
        head = head->next;
        delete t;
    }
    return 0;
}
