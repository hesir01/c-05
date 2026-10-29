#include <bits/stdc++.h>
using namespace std;

// 思路：
// 1. B-smooth 数：一个数的最大质因子 <= B，则该数为 B-smooth 数。
//    约定 1 也算（它的最大质因子视为 0，0 <= B 恒成立）。
// 2. 由于 n <= 10^6，先用筛法预处理每个数的"最小质因子" spf 数组。
// 3. 对每个 x = 1..n，通过不断除以 spf[x] 来剥离质因子，
//    最后一次除以的那个 spf 就是 x 的最大质因子。
// 4. 若该最大质因子 <= B，则计数 +1。
// 5. 统计并输出总数。

const int MAXN = 1000000;
int spf[MAXN + 1]; // 最小质因子

int main() {
    int n, B;
    cin >> n >> B;
    // 埃氏筛求最小质因子
    for (int i = 2; i <= n; i++) {
        if (spf[i] == 0) { // i 是质数
            for (int j = i; j <= n; j += i) {
                if (spf[j] == 0) spf[j] = i;
            }
        }
    }
    int cnt = 0;
    for (int x = 1; x <= n; x++) {
        int t = x, largest = 0;
        while (t > 1) {
            largest = spf[t]; // 记录当前质因子
            t /= spf[t];      // 剥掉这层
        }
        if (largest <= B) cnt++;
    }
    cout << cnt << endl;
    return 0;
}
