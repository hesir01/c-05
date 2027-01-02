// 思路：排序后去掉首尾各一个，求有效样本的平均值与最大绝对误差
// 1. n 个浮点数存入 vector，下标从 1 开始：a[1..n]，a[0] 占位。
// 2. 对 a[1..n] 排序：a[1] 是最小值，a[n] 是最大值；只去掉各一个
//    （不能直接删掉所有等于极值的数，重复极值也要保留一份）。
// 3. 有效样本是 a[2..n-1]，共 n-2 个：求平均值 avg = sum / (n - 2)。
// 4. 误差 err = max(|a[i] - avg|)，i 从 2 到 n-1，浮点取绝对值用 fabs。
// 5. 结果保留 2 位小数；用 double，排序法也天然处理所有样本全相同的情况。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<double> a(n + 1);       // a[1..n]，a[0] 占位
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }
    sort(a.begin() + 1, a.begin() + n + 1);   // 只排 a[1..n]
    double sum = 0;
    for (int i = 2; i <= n - 1; ++i) {
        sum += a[i];               // 累加有效样本 a[2..n-1]
    }
    double avg = sum / (n - 2);
    double err = 0;
    for (int i = 2; i <= n - 1; ++i) {
        err = max(err, fabs(a[i] - avg));      // 最大绝对误差
    }
    cout << fixed << setprecision(2) << avg << " " << err << "\n";
    return 0;
}
