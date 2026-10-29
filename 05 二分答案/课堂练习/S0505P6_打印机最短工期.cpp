#include <bits/stdc++.h>
using namespace std;
/*
思路：二分答案工期 T，判断是否能在 T 小时内打印 >= m 份。
1、check(T)：总产量 = sum(T / a[i])（整数除法），若 >= m 则可行；
2、T 范围 [0, m*max_a]（任一机器速度最慢时，T=m*max_a 必能产出 m
份），二分取最小可行 T。
*/
int n;
long long m, a[100005];
bool check(long long T) {
    long long sum = 0;
    for (int i = 1; i <= n; ++i) {
        sum += T / a[i]; 
        if (sum >= m)
            return true;
    }
    return false;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m;
    long long maxa = 1;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        if (a[i] > maxa)
            maxa = a[i];
    }
    long long lo = 0, hi = m * maxa, ans = hi;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (check(mid)) {
            ans = mid;
            hi = mid - 1;
        } else
            lo = mid + 1;
    }
    cout << ans << endl;
    return 0;
}
