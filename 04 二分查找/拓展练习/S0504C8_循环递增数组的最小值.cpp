#include <bits/stdc++.h>
using namespace std;
/*
思路：二分查找旋转排序数组的最小值。
1、l=0, r=n-1；只要 l<r，取中点 mid；
2、若 a[mid] > a[r]，最小值在右半段，l=mid+1；否则在左半段（含 mid），r=mid；
3、循环结束 a[l] 即最小值。
*/
int main() {
    // ios::sync_with_stdio(false);
    // cin.tie(0);
    int n;
    cin >> n;
    long long a[100005];
    for (int i = 0; i < n; ++i) cin >> a[i];
    int l = 0, r = n - 1;
    while (l < r) {
        int mid = (l + r) / 2;
        if (a[mid] > a[r]) l = mid + 1;
        else r = mid;
    }
    cout << a[l] << endl;
    return 0;
}
