/*
 * 题目：头插法建表与遍历（S0509P1）
 * 思路：
 * 1. 定义链表节点结构体 Node（值 val + 下一节点指针 next）。
 * 2. 依次读入 n 个整数，用头插法插到链表头部（新节点总是成为新表头）。
 * 3. 从头到尾遍历输出（顺序与输入相反）。
 * 4. 最后释放所有节点，防止内存泄漏。
 */
#include <bits/stdc++.h>
using namespace std;

// 链表节点
struct Node {
    long long val;  // 节点存储的值
    Node* next;     // 指向下一个节点的指针
};

Node* head = nullptr;  // 头指针

// 头插：把 x 插到链表头部
void pushFront(long long x) {
    Node* p = new Node;
    p->val = x;
    p->next = head;  // 新节点接在原头节点前面
    head = p;        // 新节点成为新的头节点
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
        pushFront(x);  // 头插建表
    }
    printList();
    return 0;
}
