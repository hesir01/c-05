/*
 * 题目：约瑟夫问题（S0509H3）
 * 思路：
 * 1. 定义链表节点 Node，把编号 1~n 依次尾插建表，再把尾节点 next 指回头节点，构成循环链表。
 * 2. 用指针 cur 指向当前报数起点（编号 1），每次报数：从 cur 出发走 k-1 步，
 *    停在的节点就是这一轮被淘汰的人；记录它的下一个节点（下一轮报数起点），
 *    由前驱节点（即被删节点的上一个）绕过它完成删除。
 * 3. 重复直到只剩最后一个人，输出其编号。
 */
#include <bits/stdc++.h>
using namespace std;

// 链表节点
struct Node {
    long long val;  // 节点存储的值（人的编号）
    Node* next;     // 指向下一个节点的指针
};

int main() {
    long long n, k;
    cin >> n >> k;
    // 先建一条 1~n 的普通单链表
    Node* head = new Node;
    head->val = 1;
    head->next = nullptr;
    Node* tail = head;
    for (long long i = 2; i <= n; i++) {
        Node* p = new Node;
        p->val = i;
        p->next = nullptr;
        tail->next = p;
        tail = p;
    }
    tail->next = head;  // 尾接头，变成循环链表
    // prev 指向 cur 的前一个节点，方便删除 cur
    Node* prev = tail;
    Node* cur = head;  // 当前报数起点（编号 1）
    long long remain = n;  // 圈内剩余人数
    while (remain > 1) {
        // 从 cur 开始报数，报数起点算第 1 个，走 k-1 步到被淘汰的人
        long long step = (k - 1) % remain;
        for (long long i = 0; i < step; i++) {
            prev = cur;
            cur = cur->next;
        }
        // 淘汰 cur：prev 绕过 cur 接到 cur 的下一个节点
        prev->next = cur->next;
        Node* del = cur;
        cur = cur->next;  // 下一个人重新开始报数
        delete del;
        remain--;
    }
    // 圈里剩下的最后一个人
    cout << cur->val << '\n';
    delete cur;
    return 0;
}
