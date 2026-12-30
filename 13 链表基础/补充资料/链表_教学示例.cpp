#include <bits/stdc++.h>
using namespace std;
struct node {
    int v;
    node *next; // 下一个节点的地址
};

node *head = nullptr; // 用于指向链表的头部
node *tail = nullptr; // 用于指向链表的尾巴

// 向头部插入元素
void addHead(int x) {
    // 新建一个节点，存入值，准备好一个节点
    node *a = new node;
    a->v = x; // 存入值
    a->next = head;
    head = a;
    if (tail == nullptr)
        tail = a; // 原来空表，头尾同一个
}
// 尾插法
void addTail(int x) {

    node *a = new node;
    a->v = x;
    a->next = nullptr;
    // 特殊：没有任何节点的时候
    if (head == nullptr) {
        head = a;
    } else {
        tail->next = a;
    }
    tail = a;
}
// 在第n个数的后面插入 x
void insert(int n, int x) {

    node *a = new node;
    a->v = x;
    a->next = nullptr;
    if (n == 0) { // 在第一个位置插入一个值
        a->next = head;
        head = a;
        if (tail == nullptr)
            tail = a; // 原来空表，头尾同一个
    } else {
        node *p = head; // p表示前驱节点
        // 创建一个指针，移动 n-1 次
        for (int i = 1; i <= n - 1; i++) {
            p = p->next;
        }
        a->next = p->next;
        p->next = a;
    }
}

// 删除 根据第一个匹配的值x删除
void deleteData(int x) {
    node *pre = nullptr;
    node *p = head; // 循环指针，代表要找的位置
    while (p != nullptr && p->v != x) {
        pre = p;
        p = p->next; // 往后找
    }
    // 没找到
    if (p == nullptr)
        return; // 没找到
    if (pre == nullptr)
        head = p->next; // 删除头，因为头节点没有前驱
    else
        pre->next = p->next;
        if (p == tail)
            tail = pre; // 删的是尾节点，tail 退回前驱
    delete p;
}
// 根据位置删除
void deletePos(int n) {

    node *pre = nullptr;
    node *p = head;

    // 移动n-1次
    for (int i = 1; i <= n - 1; i++) {
        pre = p;
        p = p->next;
    }
    if (p == nullptr)
        return;
    if (pre == nullptr)
        head = p->next;
    else {
        pre->next = p->next;
    }
    if (p == tail)
        tail = pre; // 删的是尾节点，tail 退回前驱
    delete p;
}

void printList() {
    // 创建一个循环指针指向头节点
    node *p = head;
    while (p != nullptr) {
        cout << p->v << " ";
        p = p->next; // 去下一个
    }
    cout << "\n";
}

int n;
int main() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        addTail(i);
    }
    printList();
    insert(0, 100);

    printList();

    insert(1, 200);
    printList();
    insert(2, 300);
    printList();

    deleteData(300);
    printList();
    deleteData(100);
    printList();

    deletePos(1);
    printList();
    deletePos(3);
    printList();
    return 0;
}
