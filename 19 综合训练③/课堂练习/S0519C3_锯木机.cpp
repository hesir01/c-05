/* 题目：锯木机（S0519C3）
 * 思路：
 * 1. 设锯木机高度为 H，则总木料 f(H) = Σ max(0, h[i] - H)，只要树高小于 H 就不产出。
 * 2. 单调性：H 越大，锯掉的部分越少，f(H) 单调不增。
 *    题目要求「f(H) >= m 的前提下 H 尽量大」——典型的二分答案模型。
 * 3. 二分的范围：H 最小是 0（题目保证 H = 0 时木料一定够），H 最大是最高树高
 *    （高于最高树就一根木料都没有，没有意义）。
 * 4. 二分写法：lo = 0, hi = 最高的树，ans 记录可行答案。
 *    每次取 mid，若 f(mid) >= m，说明 mid 可行，可以再往大试（ans = mid，lo = mid + 1）；
 *    否则 mid 太大，只能往小试（hi = mid - 1）。
 * 5. 若 m = 0，任何 H 都满足 f(H) >= 0，二分自然会把 H 推到最高的树，答案正确。
 * 6. 数据范围：n <= 2e4，树高 <= 1e9，最坏总木料 2e4 * 1e9 = 2e13，
 *    超过了 int 的范围，必须用 long long 累加与比较。
 */

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 20005;

int n;                  // 树的棵数
ll m;                   // 至少需要的木料
ll h[MAXN];             // 每棵树的高度
ll maxH = 0;            // 最高的树

// 计算以 H 为锯木机高度时，能得到的木料总长
ll cut(ll H) {
    ll sum = 0;
    for (int i = 0; i < n; ++i) {
        if (h[i] > H) {
            sum = sum + (h[i] - H);
        }
    }
    return sum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> m;
    for (int i = 0; i < n; ++i) {
        cin >> h[i];
        if (h[i] > maxH) maxH = h[i];
    }

    // 二分答案：在 [0, maxH] 中找满足 cut(H) >= m 的最大 H
    ll lo = 0, hi = maxH;
    ll ans = 0;
    while (lo <= hi) {
        ll mid = lo + (hi - lo) / 2;    // 防溢出的中点写法
        if (cut(mid) >= m) {
            ans = mid;                  // 可行，记录并继续往大试
            lo = mid + 1;
        } else {
            hi = mid - 1;               // 木料不够，H 必须调小
        }
    }

    cout << ans << "\n";
    return 0;
}
