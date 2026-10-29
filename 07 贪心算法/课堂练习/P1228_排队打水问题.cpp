#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、r 个水龙头，要让所有人“排队+打水”的总时间最小，依然快的先打（排序）。
2、把时间从小到大排序，按顺序轮流分配到 r 个水龙头（第 i 个人去第 i%r 个水龙头）。
3、每个水龙头上的人排队接龙：该水龙头当前结束时间 + 这个人打水时间 = 这个人结束时间。
4、所有人结束时间之和就是答案，用 long long 防溢出。
*/
long long n, r, i, t[505], tap[105], ans;

int main() {
    cin >> n >> r;
    for (i = 0; i < n; i++) cin >> t[i];
    sort(t, t + n);                   // 时间从小到大
    for (i = 0; i < n; i++) {
        long long k = i % r;          // 分配到第 k 个水龙头
        tap[k] += t[i];               // 该水龙头结束时间顺延
        ans += tap[k];                // 这个人的总时间计入答案
    }
    cout << ans << endl;
    return 0;
}
