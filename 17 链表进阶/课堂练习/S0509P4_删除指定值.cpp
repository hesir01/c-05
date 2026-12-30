/*
 * 题目：删除指定值（S0509P4）
 * 思路：
 * 1. 定义链表节点 Node，读入 n 个数用尾插法建表（维护尾指针 tail）。
 * 2. 每次查询给定值 v：从头遍历找第一个值等于 v 的节点；
 *    找到后用前驱 pre 把它删掉（删头 / 删中间尾部两种情况），找不到则不动。
 * 3. 全部查询结束后从头到尾遍历输出（空表输出空行）。
 */
#include <bits/stdc++.h>
using namespace std;

// 链表节点
struct Node {
    long long val;  // 节点存储的值
    Node* next;     // 指向下一个节点的指针
};

Node* head = nullptr;  // 头指针
Node* tail = nullptr;  // 尾指针，方便尾插

// 尾插：把 x 接到链表末尾
void pushBack(long long x) {
    Node* p = new Node;
    p->val = x;
    p->next = nullptr;
    if (head == nullptr) head = p;  // 空表：新节点就是头
    else tail->next = p;            // 旧尾接上新节点
    tail = p;
}

// 删除第一个值等于 v 的节点（找不到则不动）
void removeValue(long long v) {
    Node* pre = nullptr;
    Node* cur = head;
    while (cur != nullptr && cur->val != v) {  // 找第一个值为 v 的节点
        pre = cur;
        cur = cur->next;
    }
    if (cur == nullptr) return;            // 没找到
    if (pre == nullptr) head = cur->next;  // 删的是头节点
    else pre->next = cur->next;            // 删的是中间或尾部节点
    delete cur;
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
        pushBack(x);  // 尾插建表
    }
    int q;
    cin >> q;
    while (q--) {
        long long v;
        cin >> v;
        removeValue(v);  // 删除第一个值为 v 的节点
    }
    printList();
    return 0;
}
