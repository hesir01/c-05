/*
 * 题目：二分查找模拟器（S0517C4）
 * 思路：
 * 1. 按题目给定的固定流程模拟二分查找：
 *    l=1, r=n；每轮比较次数 +1，取 mid=(l+r)/2（整除）；
 *    a[mid]==x 成功停在 mid；a[mid]<x 则 l=mid+1；否则 r=mid-1。
 * 2. 循环结束仍未找到输出 -1。
 * 3. 最后输出「位置 比较次数」两个整数，用空格隔开。
 */
#include <bits/stdc++.h>
using namespace std;

long long a[200005];  // 升序数组

int main() {
    int n;
    long long x;
    cin >> n >> x;
    for (int i = 1; i <= n; i++) cin >> a[i];

    int l = 1, r = n;   // 查找区间左右端（1 基）
    int pos = -1;       // 找到的位置，初始 -1 表示未找到
    int cnt = 0;        // 比较次数
    while (l <= r) {
        int mid = (l + r) / 2;  // 取中点（整除）
        cnt++;                  // 每轮比较一次
        if (a[mid] == x) {      // 查找成功
            pos = mid;
            break;
        } else if (a[mid] < x) {
            l = mid + 1;        // 目标在右半
        } else {
            r = mid - 1;        // 目标在左半
        }
    }

    cout << pos << ' ' << cnt << endl;
    return 0;
}
