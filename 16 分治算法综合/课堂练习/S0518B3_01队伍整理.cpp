/*
 * 题目：01 队伍整理（S0518B3）
 * 思路：
 * 1. 只能相邻两人交换，一次交换恰好消除一个"1 在 0 前面"的倒置对；
 * 2. 所以最少交换次数 = 倒置对（逆序对）的个数，其中大的 1 在小的 0 前面；
 * 3. 用归并排序统计逆序对：分成左右两半递归排序，合并时若右半元素是 0
 *    而左半当前元素是 1，则左半剩下的所有 1 都与这个 0 构成倒置，
 *    一次性累加 leftOnes（左半还未取走的 1 的个数）；
 * 4. 倒置对最多约 n^2/2 ≈ 5*10^9，必须用 long long。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
int a[MAXN];       // 牌上的数（0 或 1）
int tmp[MAXN];     // 归并用临时数组
long long ans = 0; // 最少交换次数（倒置对总数）

// 归并排序 a[l..r]（变成 0...0 1...1），同时统计区间内的倒置对个数
void mergeSort(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    mergeSort(l, mid);               // 左半内部倒置
    mergeSort(mid + 1, r);           // 右半内部倒置
    int i = l, j = mid + 1, k = l;
    int leftOnes = 0;                // 左半还没被取走的 1 的个数
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            if (a[i] == 1) leftOnes++; // 取走左半的一个 1
            tmp[k++] = a[i++];
        } else {
            // a[i]=1 且 a[j]=0：这个 0 与左半剩下的所有 1 构成倒置
            ans += mid - i + 1;      // 左半剩下的一段全是 1（已排序）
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
