#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、班费 m 元，要买尽量多的奖品 -> 优先买便宜的。
2、把物品按单价从小到大排序，依次尽量多买（受库存和余额限制）。
3、每种物品可买 min(库存, m/单价) 件，扣钱并计数。
*/
struct Item { long long p, k; } a[105];
long long m, n, i, ans;

bool cmp(Item x, Item y) { return x.p < y.p; }   // 单价升序

int main() {
    cin >> m >> n;
    for (i = 0; i < n; i++) cin >> a[i].p >> a[i].k;
    sort(a, a + n, cmp);
    for (i = 0; i < n; i++) {
        long long buy = a[i].k;
        if (buy > m / a[i].p) buy = m / a[i].p;  // 余额不够就少买
        ans += buy;
        m -= buy * a[i].p;
    }
    cout << ans << endl;
    return 0;
}
