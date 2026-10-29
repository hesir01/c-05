/*
 * 题目：最大子段和·位置版（S0518C2）
 * 思路：
 * 1. 在最大子段和的基础上，还要输出和最大子段的起点、终点（下标从 1 开始）；
 * 2. 用分治：最优子段要么完全在左半、要么完全在右半、要么跨越中线；
 * 3. 左右两半递归求解；跨中线的情况从中点向左、向右扩展，
 *    分别记录"从中点向左的最大和及其起点"与"从中点向右的最大和及其终点"，
 *    拼起来就是跨中线的最优子段；
 * 4. 三个候选按规则比较：和最大优先；和相同时起点小优先；
 *    起点也相同则终点小优先；
 * 5. 和最大可达 5000 * 10^9 = 5*10^12，必须用 long long。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 5005;
long long a[MAXN]; // 序列（下标从 0 开始，输出时换算成 1 开始）

// 候选答案结构体：子段和 sum、起点 st、终点 ed（都按 1 开始的下标）
struct Node {
    long long sum;
    int st, ed;
};

// 比较两个候选：优先 sum 大；再比 st 小；再比 ed 小
// 若 x 更优返回 true
bool better(Node x, Node y) {
    if (x.sum != y.sum) return x.sum > y.sum;
    if (x.st != y.st) return x.st < y.st;
    return x.ed < y.ed;
}

// 求 a[l..r]（0 开始）内的最优子段（按 better 规则）
Node solve(int l, int r) {
    if (l == r) {                    // 只有一个数，子段就是它自己
        Node res;
        res.sum = a[l];
        res.st = l + 1;              // 换成 1 开始的下标
        res.ed = l + 1;
        return res;
    }
    int mid = (l + r) / 2;
    Node best = solve(l, mid);       // 完全在左半的最优
    Node right = solve(mid + 1, r);  // 完全在右半的最优
    if (better(right, best)) best = right;

    // 跨中线的最优子段：从中点向左扩展，记录最大和与起点（并列取最小起点）
    long long sum = 0, lmax = LLONG_MIN;
    int lst = mid + 1;               // 对应的起点（1 开始）
    for (int i = mid; i >= l; i--) {
        sum += a[i];
        // 用 >= 更新：i 从大到小扩展，并列时保留最小的起点 i
        if (sum >= lmax) {
            lmax = sum;
            lst = i + 1;
        }
    }
    // 从中点右边向右扩展，记录最大和与终点（并列取最小终点）
    sum = 0;
    long long rmax = LLONG_MIN;
    int red = mid + 1;               // 对应的终点（1 开始）
    for (int i = mid + 1; i <= r; i++) {
        sum += a[i];
        // 严格大于才更新，保证并列时取最小的终点 i
        if (sum > rmax) {
            rmax = sum;
            red = i + 1;
        }
    }
    Node cross;
    cross.sum = lmax + rmax;         // 跨中线的最大和
    cross.st = lst;
    cross.ed = red;
    if (better(cross, best)) best = cross;
    return best;
}

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    Node ans = solve(0, n - 1);
    cout << ans.sum << ' ' << ans.st << ' ' << ans.ed << endl;
    return 0;
}
