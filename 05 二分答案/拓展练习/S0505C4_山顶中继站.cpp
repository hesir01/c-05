#include <bits/stdc++.h>
using namespace std;
/*
思路：二分覆盖半径 r，贪心判断能否用 <= k 座中继站覆盖 [0, L]。
1、check(r)：从 cov=0 出发，每次选能覆盖 cov 的、位置最靠后的候选点架设，
   把覆盖右界推到该点 + r；用掉的中继站数 <= k 且最后 cov>=L 则可行；
2、r 范围 [0, L]，二分取最小可行 r。
*/
int n, k;
long long L, p[100005];
bool check(long long r) {
    long long cov = 0;
    int used = 0, i = 0;
    while (cov < L) {
        if (i >= n || p[i] - r > cov) return false; // 没有候选点能接上
        while (i < n && p[i] - r <= cov) i++;        // 选最靠后的可覆盖点
        cov = p[i - 1] + r;
        used++;
        if (used > k) return false;
    }
    return true;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> L >> n >> k;
    for (int i = 0; i < n; ++i) cin >> p[i];
    sort(p, p + n);
    long long lo = 0, hi = L, ans = L;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (check(mid)) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    cout << ans << endl;
    return 0;
}
