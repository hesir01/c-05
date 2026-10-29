/*
 * 题目：环形能量弧（S0521P5）
 * 思路：
 * 1. 环形最大子段和：n 个能量石排成一圈，取一段非空连续弧（可跨首尾相接处）。
 * 2. 经典转化：答案 = max(普通最大子段和, 总和 - 普通最小子段和)。
 *    「跨越首尾」的弧等价于「挖掉中间一段」，挖掉的段越"负"越好，
 *    即 总和 - 最小子段和。
 * 3. 特判：全为负数时，「总和 - 最小子段和」= 0 对应空弧，不合法，
 *    此时答案就是最大的单个能量（即普通最大子段和）。
 * 4. 两个 DP 都用「当前累积 / 重开」一次扫完，O(n)，值用 long long。
 */
#include <bits/stdc++.h>
using namespace std;

long long a[200005];  // 能量石

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];

    // 一趟同时求：普通最大子段和 maxCur、普通最小子段和 minCur、总和 total
    long long maxCur = a[1], maxBest = a[1];
    long long minCur = a[1], minBest = a[1];
    long long total = a[1];
    for (int i = 2; i <= n; i++) {
        total += a[i];
        // 最大子段和：要么接着前面，要么从 a[i] 重新开始
        maxCur = max(maxCur + a[i], a[i]);
        maxBest = max(maxBest, maxCur);
        // 最小子段和：同理取 min
        minCur = min(minCur + a[i], a[i]);
        minBest = min(minBest, minCur);
    }

    long long ans;
    if (maxBest < 0) {
        ans = maxBest;                       // 全为负数：只能取单个最大值
    } else {
        ans = max(maxBest, total - minBest); // 环形：不跨 vs 跨（挖掉最小段）
    }
    cout << ans << endl;
    return 0;
}
