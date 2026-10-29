#include <bits/stdc++.h>
using namespace std;

// 思路（归并排序）：
// 1. 递归地把区间 [l, r] 从中间切成左右两半，分别把两半排好序
// 2. 再把两个已经有序的子区间合并成一个完整的有序区间
// 3. 整体时间复杂度为 O(n log n)，可以轻松处理 20 万规模的数据
long long a[200005], tmp[200005];

// 归并排序区间 [l, r]
void merge_sort(int l, int r) {
    if (l >= r) return;                    // 区间为空或只有一个元素，已有序
    int mid = (l + r) / 2;
    merge_sort(l, mid);                    // 排好左半
    merge_sort(mid + 1, r);                // 排好右半
    // 合并两个有序子区间
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) tmp[k++] = a[i++];
        else              tmp[k++] = a[j++];
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r)   tmp[k++] = a[j++];
    for (int p = l; p <= r; p++) a[p] = tmp[p];  // 写回有序结果
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    merge_sort(1, n);
    for (int i = 1; i <= n; i++) {
        cout << a[i];
        if (i < n) cout << " ";           // 用空格隔开
    }
    cout << endl;
    return 0;
}
