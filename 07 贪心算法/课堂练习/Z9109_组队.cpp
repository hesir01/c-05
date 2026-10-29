#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、两人能力值相同才能组队；每做一题能力 +1，要让所有人都组上队且总做题数最少。
2、把所有能力值从小到大排序，相邻两人一组（0-1,2-3,...），这样配对差距最小。
3、每组中把较低的提升到较高的，花费 = 较高的 - 较低的，累加即可。
*/
long long n, i, a[105], ans;

int main() {
    cin >> n;
    for (i = 0; i < n; i++) cin >> a[i];
    sort(a, a + n);
    for (i = 0; i < n; i += 2)
        ans += a[i + 1] - a[i];       // 第 i 人提升到 a[i+1]
    cout << ans << endl;
    return 0;
}
