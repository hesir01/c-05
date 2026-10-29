#include <bits/stdc++.h>
using namespace std;
/*
思路：
1、每周生产单价 C_i，存货每周每单位花 S。要让总代价最小 -> 用“当前最便宜的可供货价”。
2、维护 best = 当前最便宜的生产价（已含之前存货摊薄的存储费）。
3、每周先更新 best = min(best, C_i)，再用 best 交付本周 Y_i 单位并累加代价。
4、为下周考虑，best 增加 S（存一周的代价）。用 long long 防溢出。
*/
long long N, S, i, C, Y, best, ans;

int main() {
    cin >> N >> S;
    best = 1e18;                      // 初始化为很大的数
    for (i = 0; i < N; i++) {
        cin >> C >> Y;
        if (C < best) best = C;       // 本周生产更便宜就更新
        ans += best * Y;              // 用最便宜价交付
        best += S;                    // 留到下周每单位多花 S
    }
    cout << ans << endl;
    return 0;
}
