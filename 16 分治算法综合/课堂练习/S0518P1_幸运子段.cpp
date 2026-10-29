/*
 * 题目：幸运子段（S0518P1）
 * 思路：
 * 1. 求最大连续非空子段和，用分治：把序列分成左右两半；
 * 2. 最优子段只有三种可能：完全在左半、完全在右半、跨越中线；
 * 3. 左右两半递归求解；跨中线的情况从中点向两边扩展，
 *    分别求出"从中点向左的最大和"与"从中点向右的最大和"，相加即为跨中线最大和；
 * 4. 三者取最大即为答案；
 * 5. 注意答案可能是负数（全负序列时取最大的单个元素），初始值不能设为 0；
 *    子段和最大可达 2*10^5 * 10^9 = 2*10^14，必须用 long long。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
long long a[MAXN]; // 序列

// 简单的 long long 取最大值函数（不使用超纲 STL）
long long mymax(long long x, long long y) {
    return x > y ? x : y;
}

// 返回 a[l..r] 中的最大连续子段和（非空）
long long solve(int l, int r) {
    if (l == r) return a[l];             // 只有一个数，子段就是它自己
    int mid = (l + r) / 2;
    long long best = mymax(solve(l, mid), solve(mid + 1, r)); // 左右两半的最优解

    // 求跨中线的最大子段和：从中点向左扩展
    long long sum = 0, lmax = LLONG_MIN;
    for (int i = mid; i >= l; i--) {
        sum += a[i];
        if (sum > lmax) lmax = sum;      // 以 mid 结尾、起点任选的最大和
    }
    // 从中点右边向右扩展
    sum = 0;
    long long rmax = LLONG_MIN;
    for (int i = mid + 1; i <= r; i++) {
        sum += a[i];
        if (sum > rmax) rmax = sum;      // 以 mid+1 开头、终点任选的最大和
    }
    // 跨中线的最优子段 = 左半最优后缀 + 右半最优前缀
    long long cross = lmax + rmax;
    if (cross > best) best = cross;
    return best;
}

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    cout << solve(0, n - 1) << endl;
    return 0;
}
