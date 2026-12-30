/*
 * 题目：倒数第 k 个伙伴（S0509C3）
 * 思路：
 * 1. 用尾插法把 n 个伙伴编号建成一条单链表（课堂知识：尾插 + 遍历）。
 * 2. 链表只能从头往后走，没法直接倒数；所以先从头遍历一遍，
 *    把编号依次抄进数组 a[1..n]。
 * 3. 倒数第 k 个 = 正数第 (n - k + 1) 个，每次询问直接输出 a[n-k+1]。
 *    不要每次重新走链表，否则 O(n*q) 会超时。
 */
#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long val;   // 编号
    Node* next;      // 下一个节点
};

Node* head = nullptr;   // 表头
Node* tail = nullptr;   // 表尾

// 尾插：把编号 x 接到链表末尾
void pushBack(long long x) {
    Node* p = new Node;
    p->val = x;
    p->next = nullptr;
    if (head == nullptr) head = p;   // 空链表：新节点就是头
    else tail->next = p;             // 旧尾接上新节点
    tail = p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        pushBack(x);
    }

    // 从头遍历，把编号抄进数组（下标从 1 开始）
    long long a[100005];
    int len = 0;
    for (Node* p = head; p != nullptr; p = p->next) {
        a[++len] = p->val;
    }

    int q;
    cin >> q;
    while (q--) {
        int k;
        cin >> k;
        cout << a[n - k + 1] << '\n';   // 倒数第 k 个 = 正数第 n-k+1 个
    }

    return 0;
}
