/*
 * 题目：逆序对（S0518C1）
 * 思路：
 * 1. 若 i < j 且 a[i] > a[j]，则 (i, j) 是一个逆序对，求逆序对总数；
 * 2. n 达到 2*10^5，冒泡的 O(n^2) 太慢，用归并排序 O(n log n) 统计；
 * 3. 分成左右两半递归：先统计各半内部的逆序对，并把两半分别排好序；
 * 4. 合并时双指针：当右半元素 a[j] 小于左半当前元素 a[i] 时，
 *    左半从 i 到 mid 的所有元素都和 a[j] 构成逆序，一次性累加 mid - i + 1；
 * 5. 答案最多约 n*(n-1)/2 ≈ 2*10^10，必须用 long long。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
int a[MAXN];       // 原数组
int tmp[MAXN];     // 归并用临时数组
long long ans = 0; // 逆序对总数

// 归并排序 a[l..r]，同时统计区间内的逆序对个数
void mergeSort(int l, int r) {
    if (l >= r) return;              // 只剩一个数，没有逆序对
    int mid = (l + r) / 2;
    mergeSort(l, mid);               // 左半内部逆序对
    mergeSort(mid + 1, r);           // 右半内部逆序对
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];       // 左边不超过右边，不构成逆序
        } else {
            // a[i] > a[j]：左半剩下的 mid-i+1 个数都比 a[j] 大且位置在前
            ans += mid - i + 1;
            tmp[k++] = a[j++];
        }
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r)   tmp[k++] = a[j++];
    for (int p = l; p <= r; p++) a[p] = tmp[p];
}

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    mergeSort(0, n - 1);
    cout << ans << endl;
    return 0;
}
