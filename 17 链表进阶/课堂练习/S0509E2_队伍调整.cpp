/* ============================================================
 * ⚠️ 拓展题 · 超纲
 * 本题用到了「排序（归并排序）+ 二分查找」，这两块知识分别属于
 * 第 04–06 章（二分）和第 15–16 章（分治 / 排序），不在本章（链表基础）
 * 教学范围内，属拓展内容，仅供了解，不要求掌握。
 *
 * 原因：若只用课堂教的链表朴素做法（每次从头顺着链表找人再删，O(n×q)），
 * 本题数据量下会超时——连官方 std 自己都会 TLE。
 * ============================================================ */

/*
 * 题目：队伍调整（S0509E2）
 * 思路：
 * 1. 先把队伍反转（第 1 个到最后、最后一个到最前），得到"反转后队伍"的下标顺序：
 *    反转后第 i 个人就是原来的第 n-i+1 个人。
 * 2. 之后要做 q 次"删除当前队伍中第一个编号为 v 的人"。
 *    如果每次删除都从头顺着链表找，最坏 O(n*q)，n、q 都是 1e5 时会超时。
 * 3. 优化思路（本质仍是链表"快照"）：
 *    - 把每个位置按"编号 v 从小到大、同一编号按位置从前到后"排序（手写归并排序）；
 *    - 这样同一编号的人排在一段连续区间里，并且区间内就是它们在队伍中的先后顺序；
 *    - 每个编号维护一个指针，指向"还没被删除的最靠前那个人"；
 *    - 每次询问 v：二分找到 v 的区间，指针向后跳过已删除的位置，删除第一个还活着的人；
 *    - 整个过程每个位置最多被跳过/删除一次，总复杂度 O((n+q) log n)。
 * 4. 最后按反转后的顺序输出还没被删除的人；若队伍空了输出 empty。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

struct Item {
    long long v;   // 编号
    int pos;       // 在"反转后队伍"中的位置（1 基）
};

Item it[MAXN], tmp[MAXN];   // 归并排序数组与辅助数组
bool dead[MAXN];            // dead[pos] = true 表示该位置的人已被删除
int ptrBlock[MAXN];         // 每个编号区间内的扫描指针（指向下一个可能活着的位置的"下标"）
int blockStart[MAXN];       // 每个"编号"在排序数组中区间的起始下标（懒建，用二分找）

// 归并排序：先按编号升序，编号相同按位置升序
void mergeSort(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    mergeSort(l, mid);
    mergeSort(mid + 1, r);
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (it[i].v < it[j].v || (it[i].v == it[j].v && it[i].pos < it[j].pos)) tmp[k++] = it[i++];
        else tmp[k++] = it[j++];
    }
    while (i <= mid) tmp[k++] = it[i++];
    while (j <= r) tmp[k++] = it[j++];
    for (int p = l; p <= r; p++) it[p] = tmp[p];
}

int n, m;      // n 个人；m = 排序后的元素个数

// 二分查找：第一个满足 it[idx].v >= v 的下标（1 基）
int lowerBound(long long v) {
    int l = 1, r = m + 1;   // [l, r)
    while (l < r) {
        int mid = (l + r) / 2;
        if (it[mid].v >= v) r = mid;
        else l = mid + 1;
    }
    return l;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n;
    long long a[MAXN];       // 原队伍
    for (int i = 1; i <= n; i++) cin >> a[i];

    // 1. 构造"反转后队伍"：位置 i 上的人是原来第 n-i+1 个
    m = 0;
    for (int i = 1; i <= n; i++) {
        it[++m].v = a[n - i + 1];
        it[m].pos = i;
    }

    // 2. 按 (编号, 位置) 排序，使同一编号的人集中成一段，段内按位置从前到后
    mergeSort(1, m);

    // 3. 初始化每个编号区间的扫描指针（懒初始化：记为区间起点）
    for (int i = 1; i <= m; i++) ptrBlock[i] = -1;   // -1 表示还没计算过
    // 直接把区间起点的指针记在"编号左端下标"上，用数组按需填写
    int lastStart = 0;
    for (int i = 1; i <= m; i++) {
        if (i == 1 || it[i].v != it[i - 1].v) {
            blockStart[i] = i;   // 该编号区间起点
            lastStart = i;
        } else {
            blockStart[i] = lastStart;  // 同一编号沿用起点
        }
    }

    // 4. 处理 q 次删除
    int q;
    cin >> q;
    while (q--) {
        long long v;
        cin >> v;
        int st = lowerBound(v);                                // v 区间左端
        if (st > m || it[st].v != v) continue;                 // 队伍里根本没这个编号
        int en = lowerBound(v + 1) - 1;                        // v 区间右端
        int &p = ptrBlock[st];                                 // 该编号的扫描指针
        if (p == -1) p = st;                                   // 首次使用：从区间起点开始
        while (p <= en && dead[it[p].pos]) p++;                // 跳过已删除的人
        if (p <= en) {                                         // 找到第一个还活着的人，删除
            dead[it[p].pos] = true;
            p++;
        }
    }

    // 5. 按反转后的顺序输出剩余的人
    bool first = true;
    for (int pos = 1; pos <= n; pos++) {
        if (dead[pos]) continue;
        if (!first) cout << ' ';
        cout << a[n - pos + 1];
        first = false;
    }
    if (first) cout << "empty";
    cout << '\n';
    return 0;
}
