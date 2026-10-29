/*
 * 题目：双数组第 k 小（S0518C3）
 * 思路：
 * 1. 两个已升序排序的数组，求合并后第 k 小的元素；
 * 2. 不真的合并，用双指针模拟归并：i 指向数组 a，j 指向数组 b；
 * 3. 每一步比较 a[i] 和 b[j]，较小者就是当前第 t 小的数，对应指针后移；
 * 4. 共走 k 步，最后取到的那个数就是答案，时间 O(n+m)。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
long long a[MAXN]; // 第一个升序数组
long long b[MAXN]; // 第二个升序数组

int main() {
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) cin >> b[i];
    int i = 0, j = 0;                // 双指针，分别指向两个数组的当前位置
    long long ans = 0;
    for (int t = 1; t <= k; t++) {   // 模拟归并，取 k 次
        if (i < n && (j >= m || a[i] <= b[j])) {
            ans = a[i++];            // a 的小，取 a，指针 i 后移
        } else {
            ans = b[j++];            // b 的小，取 b，指针 j 后移
        }
    }
    cout << ans << endl;
    return 0;
}
