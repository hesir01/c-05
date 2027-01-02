// 思路：vector 存成绩 + 求平均 + 输出高于平均的成绩
// 1. 用 vector 存 n 个成绩，下标从 1 开始：a[1..n]，a[0] 占位。
// 2. 一边读一边累加总和 sum，平均值 avg = sum / n（double），按 3 位小数输出。
// 3. 再按输入顺序遍历 a[1..n]，把严格大于 avg 的成绩逐行输出，每行一个数。
// 4. n <= 1000，成绩 <= 100，int 存成绩、double 存平均值即可。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> a(n + 1);          // a[1..n]，a[0] 占位
    double sum = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        sum += a[i];
    }
    double avg = sum / n;
    cout << fixed << setprecision(3) << avg << "\n";
    for (int i = 1; i <= n; ++i) {
        if (a[i] > avg) {
            cout << a[i] << "\n";   // 按原顺序逐行输出
        }
    }
    return 0;
}
