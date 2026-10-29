/*
 * 题目：幸运者淘汰赛（S0510B2）
 * 思路：
 * 1. 用循环单链表模拟围圈：建立编号 1~n 的 n 个节点，尾节点 next 指回头节点。
 * 2. 让指针 p 指向"报数起点（第 k 号）的前一个节点"，这样删人不用回头找前驱。
 * 3. 每轮从 p->next（报 1）出发前进 m-1 步，p 即为报 m 者的前驱；
 *    把 p->next 摘除淘汰，p 保持不动（它的下一个就是下一轮报 1 的人）。
 * 4. 淘汰 n-1 人后，圈内剩下的唯一一人（p->next）就是幸运者。
 */
#include <bits/stdc++.h>
using namespace std;

/* 循环单链表节点：val 存选手编号 */
struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(NULL) {}
};

int n, k, m;    // n 名选手，从第 k 号开始报数，报到 m 淘汰

int main() {
    scanf("%d %d %d", &n, &k, &m);
    // 1. 建单链表 1 -> 2 -> ... -> n
    Node* headList = new Node(1);
    Node* cur = headList;
    for (int i = 2; i <= n; i++) {
        cur->next = new Node(i);
        cur = cur->next;
    }
    cur->next = headList;               // 尾节点指向头，构成循环链表
    // 2. 找到第 k 号的前驱作为报数起点的前一个节点
    //    第 k 号的前驱即第 k-1 号（k=1 时前驱是尾节点）
    Node* p = cur;                      // cur 当前是尾节点
    for (int i = 1; i < k; i++) p = p->next;  // 从尾节点走 k 步到第 k 号的前驱
    // 3. 淘汰 n-1 人
    for (int cnt = 1; cnt < n; cnt++) {
        for (int i = 1; i < m; i++) p = p->next;  // 前进 m-1 步，指向报 m 者的前驱
        Node* out = p->next;              // 报 m 的选手淘汰
        p->next = out->next;              // 摘出圈
        delete out;
        // p 不动：p->next 就是下一轮报 1 的人
    }
    // 4. 圈内剩最后一人，即幸运者
    printf("%d\n", p->next->val);
    return 0;
}
