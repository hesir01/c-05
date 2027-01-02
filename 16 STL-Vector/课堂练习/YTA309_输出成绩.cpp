// 思路：求平均值（保留3位小数），再按输入顺序输出高于平均值的成绩
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int n; cin >> n;
    vector<int> a(n + 1);   // a[1..n]
    double sum = 0;
    for (int i = 1; i <= n; ++i) { cin >> a[i]; sum += a[i]; }
    double avg = sum / n;
    cout << fixed << setprecision(3) << avg << '\n';
    for (int i = 1; i <= n; ++i)
        if (a[i] > avg) cout << a[i] << '\n';
    return 0;
}
