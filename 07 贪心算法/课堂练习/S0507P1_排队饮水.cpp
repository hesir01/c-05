#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、只有 1 个出水口，第 i 个人接水时，排在他前面的人的接水时间都会变成他的等待时间。
2、要让所有人等待时间总和最小，应让接水快的人先接（交换论证：相邻两人若“慢的在前”，交换后总等待变小）。
3、把所有接水时间从小到大排序，第 i 个人（从 0 开始）要等前面 i 个人的时间之和。
4、总等待 = Σ (n-1-i) * t[i]，用 long long 防溢出。
*/
long long n, i, t[100005], ans;

int main() {
    cin >> n;
    for (i = 0; i < n; i++) cin >> t[i];
    sort(t, t + n);                   // 按接水时间从小到大排
    for (i = 0; i < n; i++)
        ans += (n - 1 - i) * t[i];    // 前面有 (n-1-i) 人，每人都让第 i 人多等 t[i]
    cout << ans << endl;
    return 0;
}
