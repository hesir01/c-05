#include <bits/stdc++.h>
using namespace std;
/*
思路：二分所有塔中的最低攻击力 M，判断能否把每座塔都抬到 >= M（升级石总数不超过 k）。
1、check(M)：所需升级石 = sum(max(0, M - a[i]))，<= k 则可行；
2、M 范围 [min_a, min_a + k]，二分取最大可行 M。
*/
int n;
long long k, a[100005], mina;
bool check(long long M) {
    long long need = 0;
    for (int i = 1; i <= n; ++i) {
        if (a[i] < M) need += M - a[i];
        if (need > k) return false;
    }
    return true;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> k;
    mina = 1e18;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        mina = min(mina, a[i]);
    }
    long long lo = mina, hi = mina + k, ans = mina;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (check(mid)) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    cout << ans << endl;
    return 0;
}
