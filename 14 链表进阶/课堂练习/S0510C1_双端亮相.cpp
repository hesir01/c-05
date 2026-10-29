/*
 * 题目：双端亮相（S0510C1）
 * 思路：
 * 1. 按输入顺序建立双向链表，同时记录头指针 headList 和尾指针 tailList。
 * 2. 用左指针 l、右指针 r 分别指向当前未亮相部分的首尾。
 * 3. 交替亮相：奇数次从左端取（输出 l 的值，l 右移一格），
 *    偶数次从右端取（输出 r 的值，r 左移一格），直到左右指针交叉。
 * 4. 用布尔变量 turnFromHead 记录本轮该从哪端取，每取一人取反一次。
 */
#include <bits/stdc++.h>
using namespace std;

/* 双向链表节点：val 存能力值 */
struct Node {
    int val;
    Node* prev;
    Node* next;
    Node(int v) : val(v), prev(NULL), next(NULL) {}
};

int n;              // 主持人数
Node* headList = NULL;  // 表头指针
Node* tailList = NULL;  // 表尾指针

int main() {
    scanf("%d", &n);
    // 1. 尾插法建双向链表
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        Node* p = new Node(x);
        if (headList == NULL) {
            headList = p;       // 第一个节点既是头也是尾
            tailList = p;
        } else {
            tailList->next = p; // 接到表尾
            p->prev = tailList;
            tailList = p;
        }
    }
    // 2. 双端交替输出：l 从头出发，r 从尾出发，向中间靠拢
    Node* l = headList;
    Node* r = tailList;
    bool turnFromHead = true;   // true 表示本轮从头部取，false 表示从尾部取
    for (int cnt = 1; cnt <= n; cnt++) {
        if (turnFromHead) {
            printf("%d", l->val);
            l = l->next;        // 左端取走后左指针右移
        } else {
            printf("%d", r->val);
            r = r->prev;        // 右端取走后右指针左移
        }
        if (cnt < n) printf(" ");
        turnFromHead = !turnFromHead;   // 3. 下一轮换另一端
    }
    printf("\n");
    return 0;
}
