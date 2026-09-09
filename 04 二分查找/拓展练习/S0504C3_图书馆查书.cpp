#include <bits/stdc++.h>
using namespace std;
/*
思路：数组严格升序，对每个查询 x 二分查找其下标（1-based），找不到输出 -1。
1、l=0, r=n-1；当 a[mid]==x 时记录答案并收缩右边界以确认存在；
2、若找到则输出下标+1，否则 -1。
*/
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, q;
    cin >> n >> q;
    long long a[100005];
    for (int i = 0; i < n; ++i) cin >> a[i];
    while (q--) {
        long long x;
        cin >> x;
        int l = 0, r = n - 1, ans = -1;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (a[mid] == x) { ans = mid; r = mid - 1; }
            else if (a[mid] < x) l = mid + 1;
            else r = mid - 1;
        }
        if (ans != -1) ans++;
        cout << ans << "\n";
    }
    return 0;
}
