/*
 * 题目：合并两个有序链表（S0509P5）
 * 思路：
 * 1. 定义链表节点 Node，分别读入两条升序序列，各自用尾插法建两条链表。
 * 2. 双指针归并：哑结点 dummy 作为结果链表的起点，指针 p1、p2 分别指向两条链表头部；
 *    每次比较 p1、p2 的值，把较小的接到结果链表尾部并后移对应指针。
 * 3. 一条链表走完后，把另一条剩余部分整段接在结果尾部。
 * 4. 从 dummy.next 开始遍历输出合并后的链表。
 */
#include <bits/stdc++.h>
using namespace std;

// 链表节点
struct Node {
    long long val;  // 节点存储的值
    Node* next;     // 指向下一个节点的指针
};

// 尾插建表：读入 cnt 个数，返回头指针
Node* buildList(int cnt) {
    Node* head = nullptr;
    Node* tail = nullptr;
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

// 合并两条升序链表，返回新链表的头指针
Node* mergeList(Node* p1, Node* p2) {
    Node dummy;           // 哑结点，方便接节点
    dummy.next = nullptr;
    Node* last = &dummy;  // 结果链表的尾
    while (p1 != nullptr && p2 != nullptr) {
        if (p1->val <= p2->val) {  // 取较小值接到结果尾部
            last->next = p1;
            p1 = p1->next;
        } else {
            last->next = p2;
            p2 = p2->next;
        }
        last = last->next;
    }
    // 把没走完的那条剩余部分整段接上
    if (p1 != nullptr) last->next = p1;
    else last->next = p2;
    return dummy.next;
}

// 遍历：从 h 开始输出（每个数后跟一个空格）
void printList(Node* h) {
    Node* p = h;
    while (p != nullptr) {
        cout << p->val << ' ';
        p = p->next;
    }
    cout << '\n';
}

int main() {
    int n, m;
    cin >> n;
    Node* head1 = buildList(n);  // 第一条升序链表
    cin >> m;
    Node* head2 = buildList(m);  // 第二条升序链表

    Node* head = mergeList(head1, head2);  // 合并

    printList(head);
    return 0;
}
