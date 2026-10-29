#include <bits/stdc++.h>
using namespace std;
/*
思路：二分最大组总和 X，贪心判断最少要分几组（每组和 <= X）。
1、check(X)：从前到后累加，超 X 就新开一组；组数 <= m 可行；
2、X 范围 [max(a), sum(a)]，二分取最小可行 X。
*/
int n, m, a[100005];
long long suma, maxa;
bool check(long long X) {
    long long cur = 0;
    int seg = 1;
    for (int i = 1; i <= n; ++i) {
        if (cur + a[i] > X) {
            seg++; // 组数+1
            cur = a[i];
        } else
            cur += a[i];
    }
    return seg <= m; // 如果组数 <= m ，说明满足条件
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m;
    suma = 0; // 最大的数
    maxa = 0; // 总和，就是一组的时候最大值
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        suma += a[i];
        maxa = max(maxa, (long long)a[i]);
    }
    long long lo = maxa, hi = suma, ans = suma;
    // 
    while (lo <= hi) {
        // mid: 代表一组的最大值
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
