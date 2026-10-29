/*
 * 题目：只留独一无二（S0509C2）
 * 思路：
 * 1. 定义链表节点 Node，读入升序序列用尾插法建表，并设一个哑结点 dummy 方便删头。
 * 2. 用 pre 指向当前已确定保留部分的前驱，cur 指向待判断节点：
 *    若 cur 与 cur->next 值相等，说明这一段值都重复了，把值等于 cur->val 的节点全部删掉
 *    （一路走到值不同的位置，pre->next 直接指向它）；
 *    若 cur 与下一个节点值不同，说明 cur 只出现一次，保留它，pre 和 cur 都后移。
 * 3. 遍历结束后从 dummy.next 输出；若为空则输出 EMPTY。
 */
#include <bits/stdc++.h>
using namespace std;

// 链表节点
struct Node {
    long long val;  // 节点存储的值
    Node* next;     // 指向下一个节点的指针
};

int main() {
    int n;
    cin >> n;
    Node* head = nullptr;  // 头指针
    Node* tail = nullptr;  // 尾指针，方便尾插
    // 尾插法建表
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        Node* p = new Node;
        p->val = x;
        p->next = nullptr;
        if (head == nullptr) head = p;
        else tail->next = p;
        tail = p;
    }
    // 哑结点，统一处理头节点被删的情况
    Node dummy;
    dummy.val = 0;
    dummy.next = head;
    Node* pre = &dummy;       // pre：已确定保留部分的前驱
    Node* cur = dummy.next;   // cur：当前待判断的节点
    while (cur != nullptr) {
        // 判断 cur 的值是否与下一个节点重复
        if (cur->next != nullptr && cur->next->val == cur->val) {
            // 这一段值重复，把所有值等于 cur->val 的节点都跳过
            long long dup = cur->val;
            while (cur != nullptr && cur->val == dup) cur = cur->next;
            pre->next = cur;  // 前驱直接接上后面的节点，重复段被删除
        } else {
            // cur 只出现一次，保留，前驱和当前一起后移
            pre = cur;
            cur = cur->next;
        }
    }
    // 输出结果
    if (dummy.next == nullptr) {
        cout << "EMPTY" << '\n';
    } else {
        bool first = true;
        for (Node* p = dummy.next; p != nullptr; p = p->next) {
            if (!first) cout << ' ';
            cout << p->val;
            first = false;
        }
        cout << '\n';
    }
    // 释放所有节点（含哑结点之后的）
    Node* cur2 = dummy.next;
    while (cur2 != nullptr) {
        Node* t = cur2;
        cur2 = cur2->next;
        delete t;
    }
    return 0;
}
