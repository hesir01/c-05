// 思路：贪心分配（模拟两柜台调度）
// 1. 问题：n 位顾客依次在时刻 0,1,2,...,n-1 到达，每个选"预计完成时间更早"的柜台；
//    若两柜台预计完成时间相同，优先选柜台 1。输出每位顾客去的柜台，以及最后一位顾客的完成时间。
// 2. 维护 free1、free2 分别为柜台 1、柜台 2 的"空闲时刻"（即上一单处理完的时刻）。
// 3. 第 i 位顾客（到达时刻 = i-1）：
//     柜台1预计完成 = max(free1, i-1) + a
//     柜台2预计完成 = max(free2, i-1) + b
//    取预计完成更小的柜台（相同取柜台 1），并更新该柜台的空闲时刻为预计完成时间。
// 4. 最后一位顾客更新后的那个柜台空闲时刻，就是最后一位顾客的完成时间（两者取较大者即为全部完成时间）。
// 5. n <= 1000，直接模拟即可，用 long long 防溢出（完成时刻可能累积）。

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, a, b;
    cin >> n >> a >> b;
    ll free1 = 0, free2 = 0;   // 两个柜台的空闲时刻
    int lastC = 1;             // 记录最后一位顾客去的柜台
    for (int i = 1; i <= n; ++i) {
        ll arrive = i - 1;                 // 到达时刻
        ll t1 = max(free1, arrive) + a;    // 柜台1预计完成
        ll t2 = max(free2, arrive) + b;    // 柜台2预计完成
        if (t1 <= t2) {                    // 柜台1更早或相等（相等优先1）
            cout << 1 << "\n";
            free1 = t1;
            lastC = 1;
        } else {
            cout << 2 << "\n";
            free2 = t2;
            lastC = 2;
        }
    }
    // 最后一位顾客的完成时间即两个柜台中较晚空闲的那个
    cout << max(free1, free2) << "\n";
    return 0;
}
