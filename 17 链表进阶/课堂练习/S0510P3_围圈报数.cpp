/*
 * 题目：围圈报数（S0510P3）
 * 思路：
 * 1. 用循环单链表模拟围圈：建立编号 1~n 的 n 个节点，尾节点的 next 指回头节点。
 * 2. 让指针 p 指向"报数起点的前一个节点"（初始为尾节点，它的 next 就是 1 号）。
 * 3. 每轮从 p->next 开始数 1，沿圈前进 m-1 步后，p 正好指向报 m 的人的前驱；
 *    输出 p->next 的编号，把它从圈中摘除（p->next = p->next->next）。
 * 4. 重复 n 轮，直到圈内无人。
 */
#include <bits/stdc++.h>
using namespace std;

/* 循环单链表节点：val 存编号 */
struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(NULL) {}
};

int n, m;   // n 个人的圈，报到 m 出列

int main() {
    scanf("%d %d", &n, &m);
    // 1. 先建不带头节点的单链表 1 -> 2 -> ... -> n
    Node* headList = new Node(1);          // 表头（1 号）
    Node* cur = headList;
    for (int i = 2; i <= n; i++) {
        cur->next = new Node(i);
        cur = cur->next;
    }
    cur->next = headList;                  // 2. 尾节点指向头，构成循环链表
    // 3. p 是"报数起点的前一个节点"，初始指向尾节点（它的 next 是 1 号）
    Node* p = cur;
    // 4. 共出列 n 次
    for (int cnt = 1; cnt <= n; cnt++) {
        // 从 p->next（报 1 的人）出发，前进 m-1 步，p 变为报 m 者的前驱
        for (int i = 1; i < m; i++) p = p->next;
        Node* out = p->next;               // 报 m 的人出列
        printf("%d\n", out->val);
        p->next = out->next;               // 从圈中摘除该节点
        delete out;                        // 释放内存
    }
    return 0;
}
