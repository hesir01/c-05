/*
 * 题目：划分大赛（S0517C1）
 * 思路：
 * 1. 手写快速排序，把 n 个整数从小到大排序。
 * 2. 数据可能有大量重复元素（甚至全部相同），为防止退化成 O(n^2)：
 *    - 基准选区间中点的值；
 *    - 划分时用「三路」思想：把小于、等于、大于基准的元素分开，
 *      等于基准的一段不再参与递归，重复元素再多也不会退化。
 * 3. 递归对「小于基准」和「大于基准」的两段继续快排。
 * 4. n 达到 2e5，用递归实现，注意每层选中点基准，深度可控。
 */
#include <bits/stdc++.h>
using namespace std;

long long a[200005];  // 待排序数组

// 三路快速排序：对区间 [l, r] 排序
void quickSort3(int l, int r) {
    if (l >= r) return;             // 区间为空或只剩一个数，无需排序
    long long pivot = a[(l + r) / 2];  // 取区间中点的值作为基准
    int i = l, j = r, p = l;        // i：当前扫描位置；p：等于基准区间的左端；j：大于基准区间的左端-1
    // 单趟划分：把区间分成 [<pivot] [==pivot] [未处理] [>pivot]
    while (i <= j) {
        if (a[i] < pivot) {         // 小于基准，放到前面
            swap(a[i], a[p]);
            i++; p++;
        } else if (a[i] > pivot) {  // 大于基准，交换到后面
            swap(a[i], a[j]);
            j--;
        } else {                    // 等于基准，留在中间，继续扫描
            i++;
        }
    }
    // 此时 [l, p-1] 都小于基准，[p, j] 都等于基准，[j+1, r] 都大于基准
    quickSort3(l, p - 1);           // 递归排左段
    quickSort3(j + 1, r);           // 递归排右段
}

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    quickSort3(1, n);
    for (int i = 1; i <= n; i++) {
        cout << a[i];
        if (i < n) cout << ' ';
    }
    cout << endl;
    return 0;
}
