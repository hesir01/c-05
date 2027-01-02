/*
 * 题目：小杨的握手问题（GESP202309C6T4）
 * 思路：
 * 1. 每位同学进教室时，要和"已经进来且学号比自己小"的同学握手；
 * 2. 按进入顺序看成排列 p[1..n]，一次握手对应一个顺序对 (i<j, p[i]<p[j])；
 *    排列元素互不相同，所以顺序对数 = 总对数 n*(n-1)/2 - 逆序对数；
 * 3. 用归并排序分治统计逆序对：合并两个有序半区时，若右半 a[j] < 左半 a[i]，
 *    则左半剩下的 a[i..mid] 都比 a[j] 大且位置在前，一次性累加 mid - i + 1；
 * 4. n <= 3*10^5，握手次数最多约 4.5*10^10，必须用 long long。
 */
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const int MAXN = 300005;
ll a[MAXN], tmp[MAXN];   // a[1..n]
ll inv = 0;              // 逆序对个数

void mergeSort(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    mergeSort(l, mid);
    mergeSort(mid + 1, r);
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            inv += mid - i + 1;
            tmp[k++] = a[j++];
        }
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r)   tmp[k++] = a[j++];
    for (int p = l; p <= r; ++p) a[p] = tmp[p];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    mergeSort(1, n);
    cout << (ll)n * (n - 1) / 2 - inv << '\n';
    return 0;
}
