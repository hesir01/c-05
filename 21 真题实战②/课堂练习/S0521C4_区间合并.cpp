/*
 * 题目：区间合并（S0521C4）
 * 思路：
 * 1. 有公共点（含端点相触）的区间可合并，求合并后剩余区间个数。
 * 2. 经典做法：按左端点从小到大排序，从左往右扫：
 *    - 若当前区间的 l <= 已合并区间的 r（端点相触也算），则合并（r 取二者较大值）；
 *    - 否则开启新区间，计数 +1。
 * 3. n <= 1e5，用「按左端点选择排序」手写排序（O(n^2) 1e10 会超时，
 *    故用手写归并排序 O(n log n)，不用超纲 STL）。
 */
#include <bits/stdc++.h>
using namespace std;

struct Seg { long long l, r; };
Seg s[100005], tmp[100005];  // 区间数组与归并辅助数组

// 归并排序：按 l 从小到大
void mergeSort(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    mergeSort(l, mid);
    mergeSort(mid + 1, r);
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (s[i].l <= s[j].l) tmp[k++] = s[i++];
        else tmp[k++] = s[j++];
    }
    while (i <= mid) tmp[k++] = s[i++];
    while (j <= r) tmp[k++] = s[j++];
    for (int p = l; p <= r; p++) s[p] = tmp[p];
}

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> s[i].l >> s[i].r;

    mergeSort(1, n);        // 按左端点排序

    long long cnt = 0;      // 剩余区间个数
    long long curL = 0, curR = -1;  // 当前合并中的区间（初始 r=-1 保证首个区间能开启）
    for (int i = 1; i <= n; i++) {
        if (s[i].l <= curR) {           // 与当前区间有公共点（端点相触也算）
            if (s[i].r > curR) curR = s[i].r;  // 扩展右端
        } else {
            cnt++;                       // 开启新区间
            curL = s[i].l;
            curR = s[i].r;
        }
    }

    cout << cnt << endl;
    return 0;
}
