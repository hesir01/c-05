/*
 * 题目：素数链（S0514C3）
 * 思路：
 * 1. 先筛出 1e6 以内所有素数：isPrime[i] = 1 表示素数，用埃氏筛，
 *    0 和 1 手动标为非素数（题目特别说明 1 不是素数）。
 * 2. 用数组模拟单向链表：val[i] 存第 i 个节点的值，nxt[i] 存后继下标，
 *    0 号下标当空指针，真正节点从 1 开始编号，按输入顺序建链。
 * 3. 遍历链表删除非素数节点（链表删除的经典写法）：
 *    用指针 cur 表示当前检查的节点，prev 表示它的前驱（0 表示没有前驱）。
 *    若 val[cur] 不是素数，就让 prev 的 next 直接指向 cur 的下一个节点，
 *    cur 后移，链表长度不变（cur 走的是新的链表）；
 *    若是素数，就保留，prev = cur，cur 后移。
 * 4. 删除完成后从头遍历输出剩余节点；若一个都没剩下（head 为空），输出 EMPTY。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXV = 1000005;       // 值域上限 1e6
const int MAXN = 100005;        // 节点数上限 1e5

int isPrime[MAXV];              // 素数标记表：1 表示素数，0 表示不是
int val[MAXN];                  // 链表中每个节点的值
int nxt[MAXN];                  // 每个节点的后继下标，0 表示空

int main() {
    // 埃氏筛：先全部当素数，再把合数筛掉
    for (int i = 2; i < MAXV; i++) isPrime[i] = 1;
    isPrime[0] = 0;
    isPrime[1] = 0;                     // 0 和 1 都不是素数
    for (int i = 2; i * i < MAXV; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j < MAXV; j = j + i) {
                isPrime[j] = 0;         // i 的倍数全是合数
            }
        }
    }

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> val[i];
    }
    // 建链
    for (int i = 1; i <= n; i++) {
        if (i < n) nxt[i] = i + 1;
        else nxt[i] = 0;
    }

    int head = 1;                   // 头节点
    int prev = 0;                   // 前驱节点，0 表示当前是头
    int cur = head;                 // 当前检查的节点
    while (cur != 0) {
        int nextNode = nxt[cur];    // 先记下原来的下一个节点
        if (!isPrime[val[cur]]) {
            // 非素数，删除：让前驱（或头指针）跨过它
            if (prev == 0) head = nextNode;
            else nxt[prev] = nextNode;
        } else {
            prev = cur;             // 是素数，保留，前驱后移
        }
        cur = nextNode;
    }

    if (head == 0) {
        cout << "EMPTY" << endl;    // 全被删光
        return 0;
    }

    // 输出剩余节点
    bool first = true;
    for (int p = head; p != 0; p = nxt[p]) {
        if (!first) cout << " ";
        cout << val[p];
        first = false;
    }
    cout << endl;
    return 0;
}
