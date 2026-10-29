/* 题目：孪生质数（S0520P3）
 * 思路：
 * 1. 用埃氏筛法把 2 ~ n+2 范围内的质数标记出来（p 最大为 n，p+2 最大为 n+2）；
 * 2. 从小到大枚举 p，若 p 和 p+2 都是质数且 p <= n，则找到一对孪生质数，计数加一；
 * 3. 输出总数。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000006;  // n 最大 10^6，p+2 最大到 10^6+2
int n;
bool isComposite[MAXN];    // true 表示合数，false 表示可能是质数
long long ans;             // 孪生质数对数

void sieve() {             // 埃氏筛：标记所有合数
    isComposite[0] = isComposite[1] = true;  // 0 和 1 不是质数
    for (int i = 2; i * i < MAXN; i++)
        if (!isComposite[i])              // i 是质数
            for (int j = i * i; j < MAXN; j += i)  // 划掉 i 的倍数
                isComposite[j] = true;
}

int main() {
    cin >> n;
    sieve();
    for (int p = 2; p <= n; p++)  // 只要求较小的 p <= n
        if (!isComposite[p] && !isComposite[p + 2])
            ans++;
    cout << ans << endl;
    return 0;
}
