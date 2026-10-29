/*
 * 题目：头插法建表与遍历（S0509P1）
 * 思路：
 * 1. 定义链表节点结构体 Node，包含值 val 和指向下一个节点的指针 next。
 * 2. 依次读入 n 个整数，每读一个就用 new 创建新节点，用头插法插到链表头部：
 *    先让新节点的 next 指向原来的头节点，再让 head 指向新节点。
 * 3. 从头到尾遍历链表，逐个输出节点的值（顺序与输入相反）。
 * 4. 最后释放所有节点，防止内存泄漏。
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
    Node* head = nullptr;  // 头指针，初始为空链表
    // 头插法建表：每读一个数就插到链表头部
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        Node* p = new Node;  // 创建新节点
        p->val = x;
        p->next = head;  // 新节点接在原头节点前面
        head = p;        // 新节点成为新的头节点
    }
    // 从头到尾遍历输出
    bool first = true;  // 控制空格，第一个数前不输出空格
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
