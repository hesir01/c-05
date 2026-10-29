/*
 * 题目：孪生质数（S0512A4）
 * 思路：
 * 1. 孪生质数指相差为 2 的一对质数 (p, p+2)。
 * 2. 用埃氏筛预处理 2~n 的质数表。
 * 3. 从小到大枚举 p，若 p 是质数且 p+2 也是质数（且 p+2 <= n），则输出这对 (p, p+2)。
 * 4. 注意 (3,5) 和 (5,7) 是不同的两对，都要输出，所以 p 从 2 开始逐个判断即可。
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100000 + 5;     // n 最大为 10^5
bool isPrime[MAXN];

int main() {
    int n;
    cin >> n;

    // 埃氏筛
    for (int i = 2; i <= n; i++) isPrime[i] = true;
    for (int i = 2; i * i <= n; i++) {
        if (isPrime[i]) {
            for (long long j = (long long)i * i; j <= n; j += i) {
                isPrime[(int)j] = false;
            }
        }
    }

    // 枚举 p，判断 p 和 p+2 是否都是质数
    for (int p = 2; p + 2 <= n; p++) {
        if (isPrime[p] && isPrime[p + 2]) {
            cout << p << " " << p + 2 << endl;
        }
    }

    return 0;
}
