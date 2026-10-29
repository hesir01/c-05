/*
 * 题目：翻转对（S0518C4）
 * 思路：
 * 1. 升级版逆序对：若 i < j 且 a[i] > 2*a[j]，称 (i, j) 为翻转对，求总数；
 * 2. 用归并排序：分成左右两半递归，统计各半内部的翻转对，
 *    并把两半分别排成升序；
 * 3. 合并前先统计跨半的翻转对：左右两半都已有序，
 *    对左半的每个 i，右半中满足 2*a[j] < a[i] 的 j 一定是一段前缀，
 *    用双指针维护这个前缀的右端点，随 i 增大只增不减，
 *    翻转对个数累加 j 的位置数；
 * 4. 注意 2*a[j] 可能超出 int，要用 long long；
 * 5. 答案最多约 2*10^10，也必须用 long long。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
long long a[MAXN];   // 原数组
long long tmp[MAXN]; // 归并用临时数组
long long ans = 0;   // 翻转对总数

// 归并排序 a[l..r]，同时统计区间内的翻转对个数
void mergeSort(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    mergeSort(l, mid);               // 左半内部翻转对
    mergeSort(mid + 1, r);           // 右半内部翻转对
    // 此时 a[l..mid] 与 a[mid+1..r] 各自升序，统计跨半的翻转对
    int j = mid + 1;                 // j：右半中第一个满足 2*a[j] < a[i] 不再成立的位置
    for (int i = l; i <= mid; i++) {
        // a[i] 递增，所以 j 只会向后移动（均摊 O(1)）
        while (j <= r && a[i] > 2 * a[j]) j++;
        // 右半的 [mid+1, j-1] 都与 a[i] 构成翻转对
        ans += j - (mid + 1);
    }
    // 正常的归并合并两个有序段
    int i = l;
    j = mid + 1;
    int k = l;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) tmp[k++] = a[i++];
        else tmp[k++] = a[j++];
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
