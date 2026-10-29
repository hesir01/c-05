/*
 * 题目：倒数第 k 个伙伴（S0509C3）
 * 思路：
 * 1. 把 n 个伙伴按输入顺序用「静态数组链表」串起来：val[i] 存编号，nxt[i] 存下一个下标。
 * 2. 链表只能从头往后走，所以先从头遍历一遍链表，把节点值依次存进数组 b[1..n]。
 * 3. 倒数第 k 个 = 正数第 (n - k + 1) 个，直接取 b[n - k + 1] 即可，O(1) 回答每次询问。
 * 4. 若每问都重新走链表，最坏 O(n*q) 会超时，所以必须先把链表遍历成数组再回答。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
long long val[MAXN];   // 节点值（伙伴编号）
int nxt[MAXN];         // 下一个节点下标，0 表示结尾
int head = 0, tail = 0, tot = 0;
long long b[MAXN];     // 把链表从头到尾"抄"进数组，便于 O(1) 查询

// 尾插建表
void insertTail(long long v) {
    val[++tot] = v;
    nxt[tot] = 0;
    if (head == 0) head = tail = tot;
    else { nxt[tail] = tot; tail = tot; }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        long long x;
        cin >> x;
        insertTail(x);       // 1. 建链表
    }

    // 2. 从头遍历链表，依次存入数组 b[1..n]
    int idx = 0;
    for (int p = head; p != 0; p = nxt[p]) {
        b[++idx] = val[p];
    }

    // 3. 回答询问：倒数第 k 个 = 正数第 n-k+1 个
    int q;
    cin >> q;
    while (q--) {
        int k;
        cin >> k;
        cout << b[n - k + 1] << '\n';
    }
    return 0;
}
