/*
 * 题目：求排列的逆序数（YTB1237）
 * 思路：
 * 1. 逆序数就是排列中"前面的数比后面的数大"的数对个数；
 * 2. 用归并排序分治求：把排列分成左右两半，分别递归求出各自内部的逆序数，
 *    并把两半分别排好序；
 * 3. 合并时用双指针：当右半的元素比左半当前元素小时，左半从当前位置 i
 *    到 mid 的所有元素都与它构成逆序，一次性累加 mid - i + 1；
 * 4. 逆序数最多约 n*(n-1)/2 ≈ 5*10^9，必须用 long long。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
long long a[MAXN];   // 存排列
long long tmp[MAXN]; // 归并用的临时数组
long long ans = 0;   // 逆序数答案

// 归并排序 a[l..r]，同时统计区间内的逆序对个数
void mergeSort(int l, int r) {
    if (l >= r) return;              // 只剩一个数，没有逆序对
    int mid = (l + r) / 2;
    mergeSort(l, mid);               // 左半部分内部逆序数
    mergeSort(mid + 1, r);           // 右半部分内部逆序数
    // 合并两个有序段 a[l..mid] 和 a[mid+1..r]
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];       // 左边的小，直接取左边，不产生逆序
        } else {
            // 右边的 a[j] 更小，它与左半剩下的所有数（位置在前、值更大）都构成逆序
            ans += mid - i + 1;
            tmp[k++] = a[j++];
        }
    }
    while (i <= mid) tmp[k++] = a[i++];  // 左半剩下的接上去
    while (j <= r)   tmp[k++] = a[j++];  // 右半剩下的接上去
    for (int p = l; p <= r; p++) a[p] = tmp[p]; // 写回原数组
}

long long buf[MAXN]; // 读入缓冲

int main() {
    int cnt = 0;
    long long x;
    // 读入全部整数；正常数据第一行是 n 后跟 n 个数
    while (cin >> x) buf[cnt++] = x;
    int n;
    if (buf[0] == cnt - 1) {         // 第一个数恰好等于后面数字个数，说明它是 n
        n = (int)buf[0];
        for (int i = 0; i < n; i++) a[i] = buf[i + 1];
    } else {                         // 兼容省略 n 的输入格式，全部当成排列
        n = cnt;
        for (int i = 0; i < n; i++) a[i] = buf[i];
    }
    mergeSort(0, n - 1);
    cout << ans << endl;
    return 0;
}
