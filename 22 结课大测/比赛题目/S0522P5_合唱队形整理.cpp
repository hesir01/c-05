#include <bits/stdc++.h>
using namespace std;

// 思路：相邻交换排序的最少次数 = 逆序对个数。
// 用归并排序在合并时统计：若左半元素 > 右半元素，则产生 (mid-l+1) 个逆序。
long long ans = 0;
vector<long long> tmp;

void merge_sort(vector<long long>& a, int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    merge_sort(a, l, mid);
    merge_sort(a, mid + 1, r);
    int i = l, j = mid + 1, k = 0;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) tmp[k++] = a[i++];
        else { tmp[k++] = a[j++]; ans += (mid - i + 1); }  // 左半剩余全部构成逆序
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (int t = 0; t < k; t++) a[l + t] = tmp[t];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    tmp.resize(n);
    ans = 0;
    merge_sort(a, 0, n - 1);
    cout << ans << "\n";
    return 0;
}
