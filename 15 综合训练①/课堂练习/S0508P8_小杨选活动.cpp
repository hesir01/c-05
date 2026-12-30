// 思路：区间调度贪心（按结束时间排序）
// 1. 问题：在若干有重叠的时间段中，选出尽可能多的互不冲突的活动。
// 2. 经典最优策略：把所有活动按"结束时间"从小到大排序。
// 3. 贪心选取：每次选结束最早、且与上一个已选活动不冲突（上一个结束 <= 当前开始）的活动。
//    这样能尽早把时间让出来，留给后面的活动，从而选到最多数量。
// 4. 相容判定：活动 A 结束时刻 eA <= 活动 B 开始时刻 sB 才算相容。
// 5. 时间值可能很大，用 long long 存储起止时刻；数组下标从 1 开始。

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 100005;

struct Act {
    ll s, e;   // 开始、结束时刻
};

bool cmp(const Act& x, const Act& y) {
    if (x.e != y.e) return x.e < y.e;   // 1. 主要按结束时间升序
    return x.s < y.s;                    // 2. 结束相同则开始早的在前
                                         //   （零长度活动如 [7,7] 才能接在 [4,7] 之后一起选上）
}

Act a[MAXN];   // a[1..n]
int n;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i].s >> a[i].e;
    }
    sort(a + 1, a + n + 1, cmp);   // 关键：按结束时间排序

    int ans = 0;
    ll last = -1;          // 上一个选中活动的结束时刻，初始为 -1（任何开始时刻都 >= 1）
    for (int i = 1; i <= n; ++i) {
        if (a[i].s >= last) {   // 当前活动开始时刻不早于上一活动结束，相容
            ans++;
            last = a[i].e;      // 更新最后结束时刻
        }
    }
    cout << ans << "\n";
    return 0;
}
