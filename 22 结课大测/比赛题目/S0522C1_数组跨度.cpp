/*
 * 题目：数组跨度（S0522C1）
 * 思路：
 * 1. 一次遍历：同时维护最大值、最小值，以及它们"首次出现"的位置（下标从 1 开始）。
 * 2. 只有当当前元素"严格大于"当前最大值（或"严格小于"最小值）时才更新，
 *    这样并列时自然保留的是最早出现的那个位置。
 * 3. 输出：最大值、最大值首次出现位置、最小值、最小值首次出现位置。
 */
#include <bits/stdc++.h>
using namespace std;

int n;                 // 元素个数（最多 10^6）
long long a[1000005];  // 存放数组元素（-10^9 ~ 10^9，用 long long 保险）
long long mx, mn;      // 最大值、最小值
int mxPos, mnPos;      // 最大值、最小值首次出现的位置

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    mx = a[1]; mxPos = 1; // 1. 用第一个元素初始化
    mn = a[1]; mnPos = 1;
    // 2. 从第二个元素开始扫一遍
    for (int i = 2; i <= n; i++) {
        if (a[i] > mx) {   // 严格更大才更新，保证"首次出现"
            mx = a[i];
            mxPos = i;
        }
        if (a[i] < mn) {   // 严格更小才更新，保证"首次出现"
            mn = a[i];
            mnPos = i;
        }
    }
    // 3. 按要求输出四个数
    printf("%lld %d %lld %d\n", mx, mxPos, mn, mnPos);
    return 0;
}
