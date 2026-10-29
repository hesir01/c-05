/*
 * 题目：合并两个有序链表（S0509P5）
 * 思路：
 * 1. 定义链表节点 Node，分别读入两条升序序列，各自用尾插法建两条链表。
 * 2. 双指针归并：设置一个哑结点 dummy 作为结果链表的起点，指针 p1、p2 分别指向两条链表头部；
 *    每次比较 p1、p2 指向的值，把较小的节点接到结果链表尾部并后移对应指针。
 * 3. 某一条链表走完后，把另一条剩余部分整段接在结果尾部。
 * 4. 从 dummy.next 开始遍历输出合并后的链表。
 */
#include <bits/stdc++.h>
using namespace std;

// 链表节点
struct Node {
    long long val;  // 节点存储的值
    Node* next;     // 指向下一个节点的指针
};

// 尾插法建表：读入 cnt 个数，返回头指针（同时通过引用更新尾指针）
Node* buildList(int cnt, Node*& tail) {
    Node* head = nullptr;
    tail = nullptr;
    for (int i = 0; i < cnt; i++) {
        long long x;
        cin >> x;
        Node* p = new Node;
        p->val = x;
        p->next = nullptr;
        if (head == nullptr) head = p;
        else tail->next = p;
        tail = p;
    }
    return head;
}

int main() {
    int n, m;
    cin >> n;
    Node* t1 = nullptr;
    Node* head1 = buildList(n, t1);  // 第一条升序链表
    cin >> m;
    Node* t2 = nullptr;
    Node* head2 = buildList(m, t2);  // 第二条升序链表

    // 哑结点，方便归并时接节点
    Node dummy;
    dummy.val = 0;
    dummy.next = nullptr;
    Node* last = &dummy;  // 结果链表的尾
    // 双指针归并：每次取较小值接到结果尾部
    Node* p1 = head1;
    Node* p2 = head2;
    while (p1 != nullptr && p2 != nullptr) {
        if (p1->val <= p2->val) {
            last->next = p1;
            p1 = p1->next;
        } else {
            last->next = p2;
            p2 = p2->next;
        }
        last = last->next;
    }
    // 把没走完的那条链表剩余部分整段接上
    if (p1 != nullptr) last->next = p1;
    else last->next = p2;

    // 从头到尾遍历输出
    bool first = true;
    for (Node* p = dummy.next; p != nullptr; p = p->next) {
        if (!first) cout << ' ';
        cout << p->val;
        first = false;
    }
    cout << '\n';
    // 释放所有节点
    Node* cur = dummy.next;
    while (cur != nullptr) {
        Node* t = cur;
        cur = cur->next;
        delete t;
    }
    return 0;
}
