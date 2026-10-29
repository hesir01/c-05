#include <bits/stdc++.h>
using namespace std;

// 思路：
// 1. 读入 n，再读入 n 个正整数 a。
// 2. 对每个 a，统计其【不同】质因子的个数：
//    - 用试除法分解 a，每遇到一个新的质因子 i（a % i == 0）就让计数器 +1；
//    - 注意要把 i 一直除尽，避免把同一个质因子重复计数。
// 3. 若不同质因子个数恰好为 2，说明它是幸运数字，输出 1，否则输出 0。

int main() {
    int n;
    cin >> n;
    while (n--) {
        int a;
        cin >> a;
        int kinds = 0;   // 不同质因子的个数
        int t = a;
        for (int i = 2; i * i <= t; i++) {
            if (t % i == 0) {
                kinds++;             // 找到一个新的质因子
                while (t % i == 0) t /= i; // 把这个质因子除干净
            }
        }
        if (t > 1) kinds++; // 剩下的 t 也是一个质因子
        cout << (kinds == 2 ? 1 : 0) << endl;
    }
    return 0;
}
