// 思路：排序后去掉首尾各一个（只去一个最大和一个最小），求其余平均值与最大绝对误差
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n; cin >> n;
    vector<double> a(n + 1);   // a[1..n]
    for (int i = 1; i <= n; ++i) cin >> a[i];
    sort(a.begin() + 1, a.begin() + n + 1);
    double sum = 0;
    for (int i = 2; i <= n - 1; ++i) sum += a[i];
    double avg = sum / (n - 2);
    double err = 0;
    for (int i = 2; i <= n - 1; ++i) err = max(err, fabs(a[i] - avg));
    cout << fixed << setprecision(2) << avg << ' ' << err << '\n';
    return 0;
}
