// 思路：区间选点贪心（按右端点排序）
// 1. 问题：在若干区间 [l, r] 上，选出尽量少的整数点，使每个区间至少被一个点覆盖。
// 2. 经典最优策略：把所有区间按"右端点 r"从小到大排序。
// 3. 贪心选取：若当前区间还没有被已选的点覆盖（即已选点 < 当前区间左端点 l），
//    就在该区间的"右端点 r"处放一个摄像头。原因：r 是当前区间最靠右、又能覆盖它的位置，
//    放在 r 既能覆盖当前区间，又给后续区间留下最大的覆盖机会。
// 4. 覆盖判定：已选的最后一个点 pos，若 pos >= 当前区间 l 则已被覆盖，否则需在 r 处新增点。
// 5. 坐标可能很大，用 long long；数组下标从 1 开始。

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 100005;

struct Seg {
    ll l, r;
};

bool cmp(const Seg& x, const Seg& y) {
    return x.r < y.r;   // 按右端点升序
}

Seg a[MAXN];   // a[1..n]
int n;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i].l >> a[i].r;
    }
    sort(a + 1, a + n + 1, cmp);   // 关键：按右端点排序

    int ans = 0;
    ll pos = -1;           // 已安装的最后一个摄像头位置，初始为 -1（保证第一个区间一定没被覆盖）
    for (int i = 1; i <= n; ++i) {
        if (pos < a[i].l) {     // 当前区间还没被覆盖
            ans++;              // 新增一个摄像头
            pos = a[i].r;       // 装在当前区间右端点
        }
    }
    cout << ans << "\n";
    return 0;
}
