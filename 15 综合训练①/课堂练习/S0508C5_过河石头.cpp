// 思路：二分答案（最小跳跃距离）
// 1. 问题：河宽 L，n 块石头位于整数位置 xi（0 < xi < L），人从 0 出发，每次最多跳 d 米，
//    只能落在石头上或对岸 L 处。求能过河的最小整数 d。
// 2. 单调性：若 d 能过河，则任何更大的 d 也一定能过河，因此可二分 d。
// 3. 检查函数 check(d)：模拟过河过程。当前在位置 cur（初始 0），
//    每次从"下一个石头"开始，找到第一个位置不超过 cur+d 的石头（或对岸 L），跳到最远可达的那个；
//    若连最近的石头都超过 cur+d 且对岸也超不过，则无法过河，返回 false。
//    技巧：把对岸 L 当作最后一块"石头"，排序后用贪心每次跳到能到达的最远位置。
// 4. 二分范围：最少 1，最多 L（一步从 0 跳到 L）。最后输出最小可行 d。
// 5. 坐标与 L 可达 1e9，但只是坐标比较，int 足够；为稳妥用 long long；数组下标从 1 开始。

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 100005;

int n;
ll L;
ll x[MAXN];   // 石头位置 x[1..n]（升序），对岸 L 单独比较

// 检查：单次最多跳 d 米能否过河
bool check(ll d) {
    ll cur = 0;          // 当前所在位置
    int i = 1;
    while (cur < L) {
        // 找到能跳到的最远位置：在 cur+1 .. cur+d 之间选最大的石头，或对岸 L
        ll nxt = cur;    // 下一步能到达的最远位置
        while (i <= n && x[i] <= cur + d) {
            nxt = x[i];  // 取石头中不超过 cur+d 的最远者
            i++;
        }
        // 注意：上面 i 已经越过所有 <= cur+d 的石头，nxt 是最近的"最远可达"
        // 但若 cur+d >= L，则可直接到对岸
        if (cur + d >= L) {
            return true;
        }
        if (nxt == cur) {
            // 没有石头可跳且到不了对岸，失败
            return false;
        }
        cur = nxt;       // 跳到最远可达的石头
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> L;
    for (int i = 1; i <= n; ++i) {
        cin >> x[i];
    }
    sort(x + 1, x + n + 1);   // 石头位置升序（题目保证互不相同，但排序更稳妥）
    ll l = 1, r = L;      // 二分跳跃距离，闭区间 [l, r]
    ll ans = -1;
    while (l <= r) {
        ll mid = l + (r - l) / 2;
        if (check(mid)) {
            ans = mid;        // mid 可行，记录答案，尝试更小
            r = mid - 1;
        } else {
            l = mid + 1;      // mid 不可行，需要更大
        }
    }
    cout << ans << "\n";
    return 0;
}
