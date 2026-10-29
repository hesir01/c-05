/* 题目：幸运数字（S0520P1）
 * 思路：
 * 1. 从 1 到 n 逐个枚举每个整数；
 * 2. 对每个数不断除以 10 取余，统计其中数字 7 出现的次数并累加；
 * 3. 输出总次数。
 */
#include <bits/stdc++.h>
using namespace std;

int n;          // 上限
long long ans;  // 数字 7 出现的总次数

int main() {
    cin >> n;
    for (int i = 1; i <= n; i++) {  // 枚举 1 ~ n 的每个数
        int x = i;
        while (x > 0) {      // 逐位检查
            if (x % 10 == 7) // 当前个位是 7 就计数一次
                ans++;
            x /= 10;         // 去掉个位继续检查
        }
    }
    cout << ans << endl;
    return 0;
}
