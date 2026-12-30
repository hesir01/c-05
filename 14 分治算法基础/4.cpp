#include <bits/stdc++.h>
using namespace std;
const int N = 2e5 + 10;
// 归并排序
int a[N], tmp[N];
void merge(int l, int mid, int r) {

    // 接下来要做讲两个有序的数组合并在一起
    int i = l, j = mid + 1, k = l; // k: 是tmp数组放了几个值
    while (i <= mid && j <= r) {

        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            tmp[k++] = a[j++];
        }
    }
    // 考虑a数组是否还剩下一些数据呢？
    while (i <= mid)
        tmp[k++] = a[i++];
    // 考虑b数组是否还剩下一些数据呢？
    while (j <= r)
        tmp[k++] = a[j++];
    // 拷贝回去，归并排序一定要拷贝a数组
    for (int x = l; x <= r; x++)
        a[x] = tmp[x];
}

void mergeSort(int l, int r) {
    // 边界
    if (l == r)
        return;
    // 拆分
    int mid = (l + r) / 2;
    mergeSort(l, mid);     // 左边排好序了
    mergeSort(mid + 1, r); // 右边拍好序了
    merge(l, mid, r);      // 合并成一个数组
}
int n;
int main() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    mergeSort(1, n); // 归并排序，时间复杂度O(nlogn)
    for (int i = 1; i <= n; i++) {
        cout << a[i] << " ";
    }

    return 0;
}
