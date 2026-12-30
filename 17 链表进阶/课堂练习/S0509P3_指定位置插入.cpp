/* ============================================================
 * ⚠️ 拓展题 · 超纲
 * 本题用到了「分块 / 块状数组」，不在本章（链表基础）教学范围内，
 * 属拓展内容，仅供了解，不要求掌握。
 *
 * 原因：若只用课堂教的链表朴素做法（每次从表头走到第 k 个位置再插入），
 * 本题数据量下会超时——连官方 std 的朴素写法自己都会 TLE。
 * ============================================================ */

/*
 * 题目：指定位置插入（S0509P3）
 * 思路：
 * 1. 操作 1 v：尾插；操作 2 k v：在第 k 个节点后插入（k=0 表示插到表头）。
 * 2. 如果用普通链表，每次操作 2 都要从头走 k 步，最坏 O(m^2)，m=1e5 会超时。
 *    因此用「块状数组」（分块 + 数组模拟）来加速定位：
 *    - 把整条链表的元素按顺序切成若干块，每块用一个数组存（块内顺序就是链表顺序）；
 *    - 记录每块当前元素个数 cnt[]，块与块之间的先后顺序就代表链表顺序；
 *    - 找「第 k 个元素」时，先按块的 cnt 累加跳过整块，再在块内定位，
 *      平均只需要扫 O(块数) + 块内 O(块大小)。
 * 3. 插入时把元素放到目标位置，块内元素整体后移一格；
 *    若某块元素过多（超过 2*B）就把它一分为二，保证每块大小维持在 B 附近。
 * 4. 最后按块的顺序、块内顺序依次输出，就是最终链表。
 */
#include <bits/stdc++.h>
using namespace std;

const int B = 350;        // 期望块大小
const int CAP = 3 * B;    // 单块容量上限（超过 2*B 就分裂）
const int MAXB = 2005;    // 块数上限

long long blk[MAXB][CAP]; // 各块的元素
int cnt[MAXB];            // 各块当前元素个数
int nb = 1;               // 当前块数（初始 1 块，为空）

// 在第 idx 块的位置 pos（1 基，pos = cnt+1 表示插到该块末尾）之前插入值 v
void insertAt(int b, int pos, long long v) {
    for (int j = cnt[b]; j >= pos; j--) blk[b][j + 1] = blk[b][j];  // 块内后移
    blk[b][pos] = v;
    cnt[b]++;
    // 块太大就分裂：后半段搬到新块（新块插在 b 之后）
    if (cnt[b] > 2 * B) {
        for (int j = nb; j > b; j--) {              // 后面的块整体后移一位
            cnt[j + 1] = cnt[j];
            for (int t = 1; t <= cnt[j]; t++) blk[j + 1][t] = blk[j][t];
        }
        nb++;
        int half = cnt[b] / 2;
        cnt[b + 1] = cnt[b] - half;
        for (int t = 1; t <= cnt[b + 1]; t++) blk[b + 1][t] = blk[b][half + t];
        cnt[b] = half;
    }
}

// 在第 k 个元素之后插入 v（k = 0 表示插到最前面）
void insertAfterK(int k, long long v) {
    if (k == 0) {                     // 插到表头
        insertAt(1, 1, v);
        return;
    }
    // 1. 找到第 k 个元素所在的块与块内位置
    int b = 1, rest = k;
    while (b <= nb && rest > cnt[b]) { rest -= cnt[b]; b++; }
    if (b > nb) {                     // 兜底：k 超出（题面保证不会发生）
        b = nb;
        rest = cnt[b];
    }
    // 2. 插到该元素后面
    insertAt(b, rest + 1, v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int m;
    cin >> m;
    while (m--) {
        int op;
        cin >> op;
        if (op == 1) {                // 1 v：尾插到最后一块的末尾
            long long v;
            cin >> v;
            insertAt(nb, cnt[nb] + 1, v);
        } else {                      // 2 k v：第 k 个元素之后插入
            int k;
            long long v;
            cin >> k >> v;
            insertAfterK(k, v);
        }
    }

    // 输出：按块的顺序、块内顺序
    bool first = true;
    for (int b = 1; b <= nb; b++) {
        for (int t = 1; t <= cnt[b]; t++) {
            if (!first) cout << ' ';
            cout << blk[b][t];
            first = false;
        }
    }
    cout << '\n';
    return 0;
}
