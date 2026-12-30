#include <bits/stdc++.h>
using namespace std;

// 思路（归并排序的分治思想统计逆序对）：
// 1. 总逆序对数量 = 左半边内部逆序对 + 右半边内部逆序对 + 左右之间形成的逆序对
// 2. 在合并两个有序子区间时，如果 左边当前数 a[i] > 右边当前数 a[j]：
//    因为左半边已经有序，所以左半边从 i 到 mid 的所有数都大于 a[j]，
//    可以一次性增加 (mid - i + 1) 个逆序对
// 3. 答案可能很大，使用 long long 防止溢出
long long a[100005], tmp[100005];
long long ans = 0;  // 累计逆序对数量

// 分治+归并，顺便统计逆序对
void merge_count(int l, int r) {
    if (l >= r) return;                    // 区间为空或只有一个元素，没有逆序对
    int mid = (l + r) / 2;
    merge_count(l, mid);                   // 统计左半内部逆序对
    merge_count(mid + 1, r);               // 统计右半内部逆序对
    // 合并两个有序子区间，并统计跨区间的逆序对
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];             // 左小，不产生逆序对
        } else {
            tmp[k++] = a[j++];
            // 左半边从 i 到 mid 都 > a[j]，新增 (mid - i + 1) 个逆序对
            ans += (mid - i + 1);
        }
    }
    while (i <= mid) tmp[k++] = a[i++];    // 左半剩余
    while (j <= r)   tmp[k++] = a[j++];    // 右半剩余
    for (int p = l; p <= r; p++) a[p] = tmp[p];  // 写回有序结果
}

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    merge_count(1, n);
    cout << ans << endl;  // 输出逆序对总数
    return 0;
}
