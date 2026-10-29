/*
 * 题目：链表排序（S0510C2）
 * 思路：
 * 1. 尾插法把 n 个热度值建成一条单链表。
 * 2. 链表选择排序：外层 p 从头出发，每轮从 p 开始扫链表找最小值节点 mn；
 * 3. 把 mn->val 与 p->val 交换（只交换节点里存的值，不动指针），
 *    然后 p 前进一格，重复直到 p 走到表尾。
 * 4. 排完序后从头顺序输出。
 */
#include <bits/stdc++.h>
using namespace std;

/* 单链表节点：val 存热度值（最大 1e9，int 可存下） */
struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(NULL) {}
};

int n;                  // 歌曲数
Node* headList = NULL;  // 表头指针
Node* tailList = NULL;  // 表尾指针（建表用）

int main() {
    scanf("%d", &n);
    // 1. 尾插法建单链表
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        Node* p = new Node(x);
        if (headList == NULL) headList = p;
        else tailList->next = p;
        tailList = p;
    }
    // 2. 链表选择排序：每轮在未排序区间 [p, 表尾) 中找最小值
    for (Node* p = headList; p != NULL; p = p->next) {
        Node* mn = p;                   // 本轮最小值节点，先假设是 p
        for (Node* s = p->next; s != NULL; s = s->next)
            if (s->val < mn->val) mn = s;   // 找到更小的就更新
        if (mn != p) {
            // 3. 只交换两个节点存的值，不动指针
            int tmp = p->val;
            p->val = mn->val;
            mn->val = tmp;
        }
    }
    // 4. 从头顺序输出
    for (Node* p = headList; p != NULL; p = p->next) {
        printf("%d", p->val);
        if (p->next != NULL) printf(" ");
    }
    printf("\n");
    return 0;
}
