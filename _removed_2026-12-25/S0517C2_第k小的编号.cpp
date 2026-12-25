/*
 * 题目：第 k 小的编号（S0517C2）
 * 思路：
 * 1. 求第 k 小的数：可以排序后直接取第 k 个（下标 k）。
 * 2. 这里用「快速选择」的分治思想：只递归包含第 k 位的一半，效率更高。
 *    - 选区间中点的值作基准，三路划分成 <基准、==基准、>基准 三段；
 *    - 若 k 落在等于段内，直接输出基准；
 *    - 否则只递归 k 所在的那一段（左段或右段），另一半不再处理。
 * 3. 每层规模至少减半，平均 O(n) 完成。
 */
#include <bits/stdc++.h>
using namespace std;

long long a[200005];  // 图书编号数组

// 快速选择：返回区间 [l, r] 中第 k 小的数（k 为区间内 1 基排名）
long long quickSelect(int l, int r, int k) {
    if (l == r) return a[l];        // 只剩一个数，就是答案
    long long pivot = a[(l + r) / 2];  // 取中点的值作基准
    int i = l, j = r, p = l;        // 三路划分指针
    while (i <= j) {
        if (a[i] < pivot) {
            swap(a[i], a[p]); i++; p++;
        } else if (a[i] > pivot) {
            swap(a[i], a[j]); j--;
        } else {
            i++;
        }
    }
    // [l, p-1] 小于基准，共 p-l 个；[p, j] 等于基准；[j+1, r] 大于基准
    if (k <= p - l) return quickSelect(l, p - 1, k);          // k 在左段
    if (k <= j - l + 1) return pivot;                          // k 在等于段
    return quickSelect(j + 1, r, k - (j - l + 1));             // k 在右段，调整排名
}

int main() {
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> a[i];
    cout << quickSelect(1, n, k) << endl;
    return 0;
}
